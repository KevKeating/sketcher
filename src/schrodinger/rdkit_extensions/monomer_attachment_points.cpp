// -------------------------------------------------------------------------
// Helpers for attachment points on HELM monomers and their atomistic
// definitions. Copyright Schrodinger LLC, All Rights Reserved.
#include "schrodinger/rdkit_extensions/monomer_attachment_points.h"

#include <optional>
#include <stdexcept>
#include <string>

#include <rdkit/GraphMol/ROMol.h>

namespace schrodinger::rdkit_extensions
{

std::optional<unsigned int>
get_attachment_point_num_from_atom_label(const RDKit::Atom& atom)
{
    std::string label;
    atom.getPropIfPresent(RDKit::common_properties::atomLabel, label);
    if (label.starts_with("_R")) {
        try {
            const int number = std::stoi(label.substr(2));
            if (number > 0) {
                return static_cast<unsigned int>(number);
            }
        } catch (const std::logic_error&) {
            // The label is not a numbered attachment point.
        }
    }
    return std::nullopt;
}

std::optional<unsigned int> get_attachment_point_num(const RDKit::Atom& atom)
{
    unsigned int number = 0;
    if (atom.getPropIfPresent(RDKit::common_properties::molAtomMapNumber,
                              number) &&
        number > 0) {
        return number;
    }
    if (const auto label_number =
            get_attachment_point_num_from_atom_label(atom)) {
        return label_number;
    }
    if (atom.getAtomicNum() == 0 && atom.getIsotope() > 0) {
        return atom.getIsotope();
    }
    return std::nullopt;
}

} // namespace schrodinger::rdkit_extensions
