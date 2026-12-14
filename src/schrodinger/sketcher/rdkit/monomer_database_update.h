#pragma once

#include <string>
#include <vector>

#include "schrodinger/sketcher/definitions.h"

namespace RDKit
{
class ROMol;
} // namespace RDKit

namespace schrodinger
{
namespace rdkit_extensions
{
class MonomerDatabase;
} // namespace rdkit_extensions

namespace sketcher
{

/**
 * A new identity for a single monomer
 */
struct MonomerReplacement {
    /// The index of the monomer to change
    unsigned int atom_idx;
    /// The HELM symbol or inline SMILES to mutate the monomer to
    std::string helm_symbol;
    /// Whether helm_symbol is an inline SMILES
    bool is_smiles;

    bool operator==(const MonomerReplacement&) const = default;
};

/**
 * Determine which monomers in the given molecule need to change so that they
 * agree with the monomer database after a database update. Equivalence
 * between structures is determined by
 * MonomerDatabase::findAllMonomersBySmiles.
 *  - An inline SMILES monomer that is equivalent to a monomer in new_db is
 *    replaced with that database monomer.
 *  - A monomer whose symbol refers to a structure in old_db is left unchanged
 *    if new_db defines the same symbol with an equivalent structure.
 *    Otherwise, it is renamed to the preferred monomer in new_db with an
 *    equivalent structure, or, if there is no such monomer, it is replaced
 *    with an inline SMILES monomer using its SMILES from old_db.
 *  - Monomers whose symbol isn't in old_db are left unchanged.
 * Ambiguous monomers (i.e. monomer lists), repetition dummy atoms, monomers
 * in polymers without a monomer database namespace (e.g. BLOB), and
 * non-monomer atoms are always left unchanged.
 *
 * @param monomer_mol The molecule to examine
 * @param new_db The monomer database that the monomers should agree with
 * @param old_db The monomer database that the current monomer symbols refer
 * to, i.e. the monomer database from before the update
 * @return The required replacements, in order of atom index
 */
[[nodiscard]] SKETCHER_API std::vector<MonomerReplacement>
find_monomer_replacements_for_database(
    const RDKit::ROMol& monomer_mol,
    const rdkit_extensions::MonomerDatabase& new_db,
    const rdkit_extensions::MonomerDatabase& old_db);

/**
 * Apply the given replacements to the molecule (see
 * rdkit_extensions::mutateMonomer)
 *
 * @param monomer_mol The molecule to modify in place
 * @param replacements The replacements to apply
 */
SKETCHER_API void
apply_monomer_replacements(RDKit::ROMol& monomer_mol,
                           const std::vector<MonomerReplacement>& replacements);

} // namespace sketcher
} // namespace schrodinger
