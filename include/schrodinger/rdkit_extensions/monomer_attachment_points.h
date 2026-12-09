#pragma once

/**
 * Numbered attachment points on HELM monomers. These helpers inspect the
 * atomistic SMILES definition of a monomer to identify its available sites;
 * the RDKit atoms passed to the monomer helpers still represent whole monomers.
 */

#include "schrodinger/rdkit_extensions/definitions.h"

#include <optional>

namespace RDKit
{
class Atom;
} // namespace RDKit

namespace schrodinger::rdkit_extensions
{

/**
 * Read a positive attachment point number from a CXSMILES atom label such as
 * "_R3". Return std::nullopt when no positive number can be read.
 */
[[nodiscard]] RDKIT_EXTENSIONS_API std::optional<unsigned int>
get_attachment_point_num_from_atom_label(const RDKit::Atom& atom);

/**
 * Get an atom's numbered attachment point, if any. Recognize a positive atom
 * map number first, then a CXSMILES "_R#" label, then an isotope number on a
 * dummy atom. Return std::nullopt if none is present.
 */
[[nodiscard]] RDKIT_EXTENSIONS_API std::optional<unsigned int>
get_attachment_point_num(const RDKit::Atom& atom);

} // namespace schrodinger::rdkit_extensions
