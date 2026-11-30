#pragma once

#include <algorithm>
#include <map>
#include <optional>
#include <stdexcept>
#include <string>
#include <variant>
#include <vector>

#include <boost/signals2/signal.hpp>

namespace schrodinger
{
namespace sketcher
{

/**
 * The value of a ViewModel field. The alternative that a field uses determines
 * what kind of widget the field can be bound to:
 *   - std::monostate: a field without a value, such as a button or a tab whose
 *     enabled, visible, or tooltip state is controlled by the ViewModel
 *   - int: a spin box, a combo box (see FieldState::choices), or a group of
 *     radio buttons
 *   - std::optional<int>: a spin box that may be left blank
 *   - std::string: a line edit
 */
using FieldValue =
    std::variant<std::monostate, int, std::optional<int>, std::string>;

/**
 * One of the allowed values for a field that the user picks from a list, e.g.
 * a combo box item or a radio button
 */
struct Choice {
    int value;
    std::string label;
    // the tooltip for this choice specifically. If this is empty, views should
    // use the field's tooltip instead (e.g. for a radio button) or show no
    // tooltip (e.g. for a combo box item).
    std::string tooltip = {};

    bool operator==(const Choice& other) const = default;
};

/**
 * Whether text that the user has entered is acceptable. These values match the
 * meaning of the QValidator::State values.
 */
enum class ValidationState {
    // the text can't become valid with more typing, so the edit should be
    // rejected
    INVALID,
    // the text isn't valid yet, but it may become valid with more typing
    INTERMEDIATE,
    ACCEPTABLE,
};

/**
 * Everything a view needs to know in order to display a single field
 */
struct FieldState {
    FieldValue value;
    bool enabled = true;
    bool visible = true;
    // the allowed range for int and std::optional<int> fields
    int minimum = 0;
    int maximum = 99;
    // the allowed values for int fields that the user picks from a list. If
    // this is empty, any value between minimum and maximum is allowed.
    std::vector<Choice> choices;
    // The tooltip for the field, which views should show for both the field's
    // widget and its label. An empty string means no tooltip. Views should not
    // set their own tooltips (e.g. in a .ui file) so that tooltips can be
    // shared between views.
    std::string tooltip;

    bool operator==(const FieldState& other) const = default;
};

/**
 * A framework-independent base class for presentation logic (in the
 * Model-View-ViewModel sense). A ViewModel stores the state of every field in
 * a view, including values as well as enabled, visible, and other display
 * state, and it emits fieldChanged whenever any of that state changes. Views
 * should:
 *   - display the state returned by getField
 *   - call setValue whenever the user edits a field
 *   - update the displayed state for a field whenever fieldChanged is emitted
 *
 * All business logic (which fields are enabled, how values are validated, how
 * a change to one field affects other fields, etc.) belongs in the ViewModel
 * subclass so that it can be shared between different view implementations.
 *
 * Subclasses must:
 *   - call addField for every field in their constructor
 *   - implement updateDerivedState to compute any state that depends on field
 *     values (e.g. enabled and visible states)
 *   - optionally implement onValueSet to respond to user edits (e.g.
 *     transferring values between fields)
 *   - wrap any public method that modifies fields in a call to update
 *
 * @tparam TField An enum class used to identify all fields in the ViewModel
 */
template <typename TField> class AbstractViewModel
{
  public:
    AbstractViewModel() = default;
    AbstractViewModel(const AbstractViewModel&) = delete;
    AbstractViewModel& operator=(const AbstractViewModel&) = delete;
    virtual ~AbstractViewModel() = default;

    /**
     * Emitted once for each field whose state has changed. The signal is
     * emitted after the ViewModel has finished updating all fields, so the
     * state returned from getField will be fully up to date for all fields.
     */
    boost::signals2::signal<void(TField)> fieldChanged;

    /**
     * @return the current state of the specified field
     */
    const FieldState& getField(const TField field) const
    {
        return m_fields.at(field);
    }

    /**
     * @return the value of the specified field
     * @tparam T The FieldValue alternative used for the field
     * @throw std::bad_variant_access if the field uses a different alternative
     */
    template <typename T> const T& getValue(const TField field) const
    {
        return std::get<T>(getField(field).value);
    }

    /**
     * @return the value of the specified int field converted to an enum
     */
    template <typename TEnum> TEnum getEnumValue(const TField field) const
    {
        return static_cast<TEnum>(getValue<int>(field));
    }

    /**
     * @return whether the field is both enabled and visible. Values for
     * inactive fields are ignored when the ViewModel reports its results.
     */
    bool isActive(const TField field) const
    {
        auto& state = getField(field);
        return state.enabled && state.visible;
    }

    /**
     * Set the value of a field in response to the user editing it. Values
     * outside of the field's range will be clamped to the range.
     * @throw std::invalid_argument if the value is the wrong type for the
     * field or isn't one of the field's choices
     */
    void setValue(const TField field, const FieldValue& value)
    {
        auto new_value = coerceValue(field, value);
        auto old_value = getField(field).value;
        if (new_value == old_value) {
            return;
        }
        update([&]() {
            m_fields.at(field).value = new_value;
            onValueSet(field, old_value);
        });
    }

    /**
     * Determine whether the user should be allowed to enter the given text
     * into a text field. The default implementation accepts any text.
     */
    virtual ValidationState validateText(const TField field,
                                         const std::string& text) const
    {
        return ValidationState::ACCEPTABLE;
    }

  protected:
    /**
     * Add a new field to the ViewModel. This should only be called from the
     * subclass constructor.
     */
    void addField(const TField field, const FieldState& state)
    {
        m_fields.insert_or_assign(field, state);
    }

    /**
     * Run the given function, which may modify any number of fields. Once the
     * function has finished, updateDerivedState will be called and
     * fieldChanged will be emitted for each field whose state changed. Calls
     * may be nested, in which case derived state is updated and signals are
     * emitted only once the outermost call finishes.
     */
    template <typename TFunc> void update(TFunc&& func)
    {
        const bool outermost = m_update_depth == 0;
        if (outermost) {
            m_snapshot = m_fields;
        }
        ++m_update_depth;
        try {
            func();
        } catch (...) {
            finishUpdate(outermost);
            throw;
        }
        finishUpdate(outermost);
    }

    /**
     * @return a modifiable reference to the specified field's state. This
     * may only be called inside of update or updateDerivedState so that
     * fieldChanged is emitted for any changes.
     * @throw std::logic_error if called outside of an update
     */
    FieldState& mutableField(const TField field)
    {
        if (m_update_depth == 0) {
            throw std::logic_error("Fields may only be modified in update().");
        }
        return m_fields.at(field);
    }

    /**
     * Set a field's value without calling onValueSet. Like mutableField, this
     * may only be called inside of update or updateDerivedState.
     */
    void setFieldValue(const TField field, const FieldValue& value)
    {
        auto new_value = coerceValue(field, value);
        mutableField(field).value = new_value;
    }

    /**
     * Respond to the user setting a new value for a field, e.g. by updating
     * the values of other fields. This method is called inside of update, so
     * there's no need to call update from within it.
     * @param field The field that was set. Its state already contains the new
     * value.
     * @param old_value The previous value of the field
     */
    virtual void onValueSet(const TField field, const FieldValue& old_value)
    {
    }

    /**
     * Update all state that's derived from field values, such as enabled and
     * visible states. This method is called at the end of every update, so
     * implementations should compute all derived state from scratch.
     */
    virtual void updateDerivedState() = 0;

  private:
    std::map<TField, FieldState> m_fields;
    // the field states at the start of the outermost update, used to determine
    // which fields have changed
    std::map<TField, FieldState> m_snapshot;
    int m_update_depth = 0;

    /**
     * Make sure that the value is the correct type for the field, and clamp
     * int values to the field's range
     */
    FieldValue coerceValue(const TField field, const FieldValue& value) const
    {
        auto& state = getField(field);
        if (value.index() != state.value.index()) {
            throw std::invalid_argument("Incorrect value type for field.");
        }
        auto clamp = [&state](const int val) {
            return std::clamp(val, state.minimum, state.maximum);
        };
        if (auto* int_val = std::get_if<int>(&value)) {
            if (state.choices.empty()) {
                return clamp(*int_val);
            }
            auto is_match = [int_val](const Choice& choice) {
                return choice.value == *int_val;
            };
            if (std::none_of(state.choices.begin(), state.choices.end(),
                             is_match)) {
                throw std::invalid_argument("Value is not a valid choice.");
            }
        } else if (auto* opt_val = std::get_if<std::optional<int>>(&value)) {
            if (opt_val->has_value()) {
                return std::optional<int>(clamp(**opt_val));
            }
        }
        return value;
    }

    void finishUpdate(const bool outermost)
    {
        if (outermost) {
            updateDerivedState();
        }
        --m_update_depth;
        if (!outermost) {
            return;
        }
        // determine which fields changed before emitting any signals in case a
        // slot triggers another update
        std::vector<TField> changed_fields;
        for (const auto& [field, state] : m_fields) {
            if (state != m_snapshot.at(field)) {
                changed_fields.push_back(field);
            }
        }
        m_snapshot.clear();
        for (auto field : changed_fields) {
            fieldChanged(field);
        }
    }
};

} // namespace sketcher
} // namespace schrodinger
