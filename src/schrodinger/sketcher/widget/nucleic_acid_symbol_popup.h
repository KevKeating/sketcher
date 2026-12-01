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
 * Popup showing the analogs of a standard nucleic acid base, sugar or
 * phosphate button. See MonomerSymbolPopup.
 */
class SKETCHER_API NucleicAcidSymbolPopup : public MonomerSymbolPopup
{
  public:
    /**
     * @param standard_symbol The standard base, sugar or phosphate's symbol
     * @param analog_symbols The symbols of its analogs
     * @param parent The parent widget
     */
    NucleicAcidSymbolPopup(const std::string& standard_symbol,
                           const std::vector<std::string>& analog_symbols,
                           QWidget* parent = nullptr);
};

} // namespace sketcher
} // namespace schrodinger
