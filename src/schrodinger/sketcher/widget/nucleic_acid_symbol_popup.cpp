#include "schrodinger/sketcher/widget/nucleic_acid_symbol_popup.h"

#include "schrodinger/sketcher/model/sketcher_model.h"
#include "schrodinger/sketcher/rdkit/monomer_analog.h"

namespace schrodinger
{
namespace sketcher
{

NucleicAcidSymbolPopup::NucleicAcidSymbolPopup(
    const std::string& standard_symbol,
    const std::vector<std::string>& analog_symbols, QWidget* parent) :
    MonomerSymbolPopup(MonomerToolType::NUCLEIC_ACID, "na_analog",
                       standard_symbol, analog_symbols,
                       get_natural_analog_for_na_button(standard_symbol),
                       parent)
{
}

} // namespace sketcher
} // namespace schrodinger
