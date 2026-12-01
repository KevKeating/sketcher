#include "schrodinger/sketcher/widget/amino_acid_symbol_popup.h"

#include "schrodinger/sketcher/model/sketcher_model.h"

namespace schrodinger
{
namespace sketcher
{

AminoAcidSymbolPopup::AminoAcidSymbolPopup(
    const std::string& standard_symbol,
    const std::vector<std::string>& analog_symbols, QWidget* parent) :
    MonomerSymbolPopup(MonomerToolType::AMINO_ACID, "analog", standard_symbol,
                       analog_symbols, standard_symbol, parent)
{
}

} // namespace sketcher
} // namespace schrodinger
