#pragma once

/**
 * Numbered attachment points in the atomistic structure of a HELM monomer
 * (e.g. a monomer database SMILES or an inline SMILES monomer). The atoms and
 * molecules passed to these functions belong to the atomistic monomer
 * definition, not to a monomeric molecule in which each atom represents a
 * whole monomer.
 */

#include "schrodinger/rdkit_extensions/definitions.h"

#include <optional>

namespace RDKit
{
class Atom;
class RWMol;
} // namespace RDKit

namespace schrodinger::rdkit_extensions
{

/**
 * Read a positive attachment point number from a CXSMILES atom label such as
 * "_R3". Return std::nullopt when no positive number can be read.
 */
[[nodiscard]] RDKIT_EXTENSIONS_API std::optional<unsigned int>
getAttachmentPointNumFromAtomLabel(const RDKit::Atom& atom);

/**
 * Get an atom's numbered attachment point, if any. Recognize a positive atom
 * map number first, then a CXSMILES "_R#" label, then an isotope number on a
 * dummy atom. Return std::nullopt if none is present.
 */
[[nodiscard]] RDKIT_EXTENSIONS_API std::optional<unsigned int>
getAttachmentPointNum(const RDKit::Atom& atom);

/**
 * Normalize numbered attachment points in an atomistic monomer molecule so each
 * is represented by a dummy atom with a CXSMILES atom label such as "_R1".
 * Attachment points may initially be represented by atom-map numbers,
 * isotope-numbered dummy atoms, or CXSMILES atom labels. Atom-mapped leaving
 * atoms are replaced by labeled dummy atoms. A heavy atom marked only with a
 * CXSMILES label receives a new bonded dummy atom.
 */
RDKIT_EXTENSIONS_API void normalizeAttachmentPoints(RDKit::RWMol& mol);

} // namespace schrodinger::rdkit_extensions
