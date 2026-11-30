#pragma once

#include <QComboBox>
#include <QElapsedTimer>
#include <QList>
#include <QPointF>
#include <QString>
#include <QVariant>

#include "schrodinger/sketcher/definitions.h"

class QKeyEvent;
class QMouseEvent;
class QStandardItemModel;

namespace schrodinger
{
namespace sketcher
{

/**
 * A combo box that lets the user check any number of its items.
 *
 * Every item added to the combo box (e.g. with addItem() or addItems()) is
 * user-checkable and starts unchecked. Clicking an item in the dropdown, or
 * pressing Space on it, toggles it and keeps the dropdown open. Pressing the
 * mouse button on the combo box, dragging into the dropdown and releasing over
 * an item also toggles that item and keeps the dropdown open. Pressing Enter
 * or Return toggles the item and closes the dropdown. Escape or a click
 * outside the dropdown closes it.
 *
 * The dropdown highlights the item that keyboard input applies to, i.e. the
 * view's current item, by selecting it. Since the current item isn't
 * meaningful to the user when several items are checked, the dropdown opens
 * with no highlight. Hovering over an item highlights it and makes it current,
 * and pressing Space or a navigation key highlights the current item. The
 * first press of Up or Down only reveals the highlight, without moving it.
 *
 * The combo box displays its checked items joined with ", " in item order,
 * "Any" when every item is checked, or "None" when no item is checked. The
 * current index is not used.
 */
class SKETCHER_API MultiSelectComboBox : public QComboBox
{
    Q_OBJECT
  public:
    MultiSelectComboBox(QWidget* parent = nullptr);

    /**
     * Check exactly the items whose Qt::UserRole data is in the given list,
     * and uncheck all others. This emits checkedItemsChanged() at most once.
     */
    void setCheckedData(const QList<QVariant>& data);

    /**
     * @return The Qt::UserRole data of the checked items, in item order
     */
    QList<QVariant> checkedData() const;

    /**
     * Check or uncheck the item at the given index
     */
    void setItemChecked(int index, bool checked);

    /**
     * @return Whether the item at the given index is checked
     */
    bool isItemChecked(int index) const;

    /**
     * @return The text that the combo box displays: the checked items' text
     * joined with ", ", "Any" if every item is checked, or "None" if no item
     * is checked
     */
    QString getDisplayText() const;

    /**
     * Overridden QComboBox method: make room for the widest text that the
     * combo box can display
     */
    QSize sizeHint() const override;

    /**
     * Overridden QComboBox methods: clear any highlight in the dropdown when
     * it opens and any hover highlight when it closes
     */
    void showPopup() override;
    void hidePopup() override;

  signals:
    /**
     * Emitted whenever an item is checked or unchecked, whether by the user or
     * programmatically
     */
    void checkedItemsChanged();

  protected:
    /**
     * Overridden QObject method: toggle items in the dropdown in response to
     * clicks, press-drag-releases and key presses without closing it
     */
    bool eventFilter(QObject* watched, QEvent* event) override;

    /**
     * Overridden QComboBox method: if the press opens the dropdown, remember
     * where and when, so that releasing the button over an item can toggle it
     */
    void mousePressEvent(QMouseEvent* event) override;

    /**
     * Overridden QWidget method: while the button that opened the dropdown is
     * held, make the dropdown item under the cursor current, which highlights
     * it. Since the press landed on the combo box before the dropdown opened,
     * Qt may deliver the following moves to the combo box rather than to the
     * dropdown.
     */
    void mouseMoveEvent(QMouseEvent* event) override;

    /**
     * Overridden QComboBox method: if this releases the button that opened the
     * dropdown, toggle the dropdown item under the cursor. As with moves, Qt
     * may deliver this release to the combo box rather than to the dropdown.
     */
    void mouseReleaseEvent(QMouseEvent* event) override;

    /**
     * Overridden QComboBox method: paint the display text instead of the
     * current item's text
     */
    void paintEvent(QPaintEvent* event) override;

  private:
    /**
     * Toggle the item at the given row in response to the user, unless the
     * item is disabled
     *
     * @return Whether the item was toggled
     */
    bool toggleItemByUser(int row);

    /**
     * Respond to a key press in the dropdown
     *
     * @return Whether the key press was handled, in which case the view
     * shouldn't also handle it
     */
    bool handleDropdownKeyPress(QKeyEvent* event);

    /**
     * Respond to a mouse button release in the dropdown's viewport
     */
    void handleDropdownMouseRelease(QMouseEvent* event);

    /**
     * Respond to the release of the button whose press on the combo box opened
     * the dropdown, wherever Qt delivers it, by toggling the dropdown item
     * under the cursor if the release ends a press-drag-release
     */
    void handleOpeningPressRelease(QMouseEvent* event);

    /**
     * @return The row of the dropdown item at the given global position, or -1
     * if there is none, including when the dropdown doesn't cover the position
     */
    int getDropdownRowAt(const QPointF& global_pos) const;

    /**
     * @return Whether the given release, which ends a press on the combo box
     * that opened the dropdown, is the end of a press-drag-release rather than
     * of a quick click. As in QComboBox, it is if the mouse moved away from
     * where it was pressed or if the button was held for longer than the
     * double-click interval. Otherwise, the release would toggle whichever
     * item the dropdown opened under the cursor, which happens with styles
     * that position the dropdown over the combo box, such as Fusion.
     */
    bool isDragRelease(QMouseEvent* event) const;

    /**
     * @return Whether the dropdown's current item is highlighted, i.e.
     * selected
     */
    bool isCurrentItemHighlighted() const;

    /**
     * Highlight the dropdown's current item by selecting it
     */
    void highlightCurrentItem();

    /**
     * Fill the dropdown's empty space, including the spacing around each
     * item, with the same color as the items' background. Styles that draw
     * the dropdown like a menu, such as Fusion, fill each item with the menu's
     * window color instead of the view's base color, so without this the
     * spacing would show up as stripes of the base color.
     */
    void updateDropdownBackground();

    /**
     * Make newly added items checkable and unchecked
     */
    void onRowsInserted(const QModelIndex& parent, int first, int last);

    /**
     * Emit checkedItemsChanged() if the check state changed
     */
    void onDataChanged(const QModelIndex& top_left,
                       const QModelIndex& bottom_right,
                       const QList<int>& roles);

    /**
     * Clear the dropdown's hover highlight
     */
    void clearHoverHighlight();

    QStandardItemModel* m_model = nullptr;
    // The row that a mouse press in the dropdown landed on, or -1
    int m_pressed_row = -1;
    // Whether a press on the combo box opened the dropdown and its button
    // hasn't been released yet
    bool m_dropdown_opened_by_press = false;
    // The global position of the press that opened the dropdown
    QPointF m_opening_press_pos;
    // Started by the press that opened the dropdown
    QElapsedTimer m_opening_press_timer;
    // Whether checkedItemsChanged() is suppressed during a batch update
    bool m_suppress_changed_signal = false;
    // Whether a check state changed while checkedItemsChanged() was suppressed
    bool m_changed_while_suppressed = false;
};

} // namespace sketcher
} // namespace schrodinger
