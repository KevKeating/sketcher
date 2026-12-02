#pragma once

#include <string>
#include <unordered_map>
#include <vector>

#include "schrodinger/rdkit_extensions/monomer_database.h"
#include "schrodinger/sketcher/definitions.h"
#include "schrodinger/sketcher/model/monomer_database_filter.h"
#include "schrodinger/sketcher/widget/modular_popup.h"

class QToolButton;

namespace schrodinger
{
namespace sketcher
{

enum class MonomerToolType;

/**
 * The long-press popup of a standard monomer button in the monomer tool
 * widget.
 *
 * The popup's monomers are fixed at construction: the button's standard
 * monomer (ID 0), followed by its analogs (IDs 1+), which are expected to be
 * the core monomers with that natural analog. Loading a custom monomer database
 * never adds, removes or reorders them. Their tooltips show the effective
 * (custom-first) definitions, since that's what gets drawn, so they follow the
 * database (see updateFromDatabase()).
 *
 * The popup also has a Monomer Database entry (`analog_monomer_db_btn`) after
 * the monomers. It isn't a selectable monomer: clicking it closes this popup
 * and emits monomerDatabaseRequested() to open the Monomer Database popup
 * filtered to this popup's polymer type and natural analog. The entry is only
 * shown when that filter matches at least one monomer in the Monomer Database
 * popup's table.
 */
class SKETCHER_API MonomerSymbolPopup : public ModularPopup
{
    Q_OBJECT
  public:
    /**
     * @return The HELM symbol for the given button ID, or an empty string if
     * there's no such button
     */
    QString getSymbolForId(int id) const;

    /**
     * Update the monomers' tooltips from their effective (custom-first)
     * definitions, and show the Monomer Database entry only if its filter
     * matches any of the given monomers. If the popup is open, it's resized to
     * fit.
     *
     * Note that this never changes the popup's monomers or which one is
     * checked.
     *
     * @param database_monomers The monomers in the Monomer Database popup's
     * table, i.e. the result of get_monomer_database_table_monomers()
     */
    void updateFromDatabase(
        const std::vector<rdkit_extensions::MonomerInfo>& database_monomers);

    /**
     * @return The filter that the Monomer Database entry opens the Monomer
     * Database popup with
     */
    MonomerDatabaseFilter getMonomerDatabaseFilter() const;

    /**
     * @return Whether there's nothing in the popup to choose other than the
     * standard monomer, i.e. there are no analogs and the Monomer Database
     * entry is hidden
     */
    bool isEmpty() const;

  signals:
    /**
     * Emitted when the user clicks the Monomer Database entry. The arguments
     * are for make_natural_analog_filter(): this popup's polymer type, and its
     * natural analog.
     */
    void monomerDatabaseRequested(MonomerDbPolymerType polymer_type,
                                  NaturalAnalogFilter analog,
                                  const std::string& specific_analog);

  protected:
    /**
     * @param page The side bar page that the popup's button is on
     * @param object_name_prefix The prefix for the monomer buttons' object
     * names, which are "<object_name_prefix>_<symbol>_btn"
     * @param standard_symbol The symbol of the button's standard monomer
     * @param analog_symbols The symbols of the standard monomer's analogs
     * @param natural_analog The natural analog that the Monomer Database entry
     * filters by. This is normally the standard symbol, but it's R for dR.
     * @param parent The parent widget
     */
    MonomerSymbolPopup(MonomerToolType page,
                       const std::string& object_name_prefix,
                       const std::string& standard_symbol,
                       const std::vector<std::string>& analog_symbols,
                       const std::string& natural_analog,
                       QWidget* parent = nullptr);

    void generateButtonPackets() override;
    int getButtonIDToCheck() override;

  private:
    /**
     * Set each monomer's tooltip to its effective (custom-first) name
     */
    void updateToolTips();

    /**
     * Close the popup and request the Monomer Database popup
     */
    void onMonomerDatabaseButtonClicked();

    MonomerToolType m_page;
    rdkit_extensions::ChainType m_chain_type;
    std::string m_natural_analog;
    std::unordered_map<int, rdkit_extensions::MonomerID> m_id_to_monomer;
    QToolButton* m_monomer_db_button = nullptr;
};

} // namespace sketcher
} // namespace schrodinger
