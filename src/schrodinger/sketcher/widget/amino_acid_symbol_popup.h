#pragma once

#include <string>
#include <vector>

#include "schrodinger/sketcher/definitions.h"
#include "schrodinger/sketcher/widget/monomer_symbol_popup.h"

namespace schrodinger
{
namespace sketcher
{

/**
 * Popup showing the analogs of a standard amino acid button, e.g. D-amino
 * acids and N-methyl variants. See MonomerSymbolPopup.
 */
class SKETCHER_API AminoAcidSymbolPopup : public MonomerSymbolPopup
{
  public:
    /**
     * @param standard_symbol The standard amino acid's one-letter code
     * @param analog_symbols The symbols of its analogs
     * @param parent The parent widget
     */
    AminoAcidSymbolPopup(const std::string& standard_symbol,
                         const std::vector<std::string>& analog_symbols,
                         QWidget* parent = nullptr);
};

} // namespace sketcher
} // namespace schrodinger
