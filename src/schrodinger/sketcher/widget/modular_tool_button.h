#pragma once
#include "schrodinger/sketcher/definitions.h"
#include "schrodinger/sketcher/widget/tool_button_with_popup.h"

namespace schrodinger
{
namespace sketcher
{

class ModularPopup;

/**
 * A button that allows you to swap out its appearance/functionality via popup.
 *
 * Meant to be used with the `ModularPopup` class. Additionally, when a new
 * functionality is selected via the popup, this button will replace its icon
 * with that of the selected button, as well as its assigned enum-based integer
 * value.
 */
class SKETCHER_API ModularToolButton : public ToolButtonWithPopup
{
    Q_OBJECT
  public:
    ModularToolButton(QWidget* parent = nullptr);
    void setPopupWidget(QWidget* popup) override;

    /**
     * @return The integer enum value currently assigned to this button.
     */
    int getEnumItem();

    /**
     * Assign the integer enum value for this button.
     *
     * The integer enum value on this button can be used to determine its
     * intended functionality.
     */
    void setEnumItem(int enum_int);

    /**
     * Update the button's text, icon and tooltip to match the corresponding
     * button in the popup, e.g. after that button's tooltip changed. This only
     * refreshes the button's appearance: it doesn't click the button, emit any
     * signals or change the enum item.
     */
    void updateButton();

    /**
     * Overridden ToolButtonWithPopup method: the tooltip only mentions the
     * popup while the popup is enabled
     */
    void setPopupEnabled(bool enabled) override;

  signals:
    void enumChanged();

  protected:
    int m_enum_int = -1;

  protected slots:
    /**
     * Respond to a change in the popup widget's selection state by updating the
     * enum integer and icon assigned to this button.
     */
    void onPopupSelectionChanged(int enum_int);
};

} // namespace sketcher
} // namespace schrodinger
