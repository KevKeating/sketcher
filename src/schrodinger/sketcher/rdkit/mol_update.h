#pragma once

#include <string>

#include <boost/shared_ptr.hpp>

#include "schrodinger/sketcher/definitions.h"

namespace RDKit
{
class Atom;
class ROMol;
class RWMol;
} // namespace RDKit

namespace schrodinger
{
namespace sketcher
{

/**
 * Prepare an RDKit molecule for editing by normalizing hydrogen counts,
 * generating 2D coordinates and updating stereochemistry.
 *
 * @param mol The molecule to prepare for use in the sketcher
 */
SKETCHER_API void prepare_mol(RDKit::ROMol& mol);

/**
 * Convert explicit H counts that RDKit can infer from valence to implicit Hs.
 * Hydrogen atoms in the molecular graph are kept.
 * @pre The molecule's property cache is up to date.
 */
void make_redundant_h_counts_implicit(RDKit::ROMol& mol);

/**
 * Remove fixed Hs from an atom, one at a time, until it no longer has a
 * valence violation. Use this after an edit, such as adding a bond, leaves an
 * atom with too many fixed Hs, as in a pyrrole [nH] with a new substituent.
 * If removing all of the fixed Hs doesn't resolve the violation, the atom is
 * left unchanged. If it does, RDKit is allowed to infer the remaining H count
 * as long as it would infer the same count. Query atoms are left unchanged.
 *
 * @param[in,out] atom The atom to update. Its property cache must be up to
 * date.
 */
SKETCHER_API void release_h_count_causing_valence_violation(RDKit::Atom& atom);

/**
 * Clear STEREOANY left behind when a selection excludes a wavy neighbor.
 * Only use on Sketcher molecules, where EITHERDOUBLE identifies crossed bonds.
 */
void clear_orphaned_double_bond_stereo(RDKit::ROMol& mol);

/**
 * Parse an extended SMILES string, such as a SMILES monomer's residue name or a
 * monomer's SMILES from the monomer database, and prepare the resulting
 * molecule with prepare_mol(). The SMILES is used as-is, so any capping groups
 * and atom-map numbers are kept.
 *
 * @param smiles The extended SMILES to parse
 * @return The prepared molecule, or nullptr if the SMILES can't be parsed or
 * the molecule can't be prepared. This never throws.
 */
SKETCHER_API boost::shared_ptr<RDKit::RWMol>
get_prepared_mol_from_smiles(const std::string& smiles);

/**
 * Update an RDKit molecule after any change is made to its underlying
 * chemistry. This includes any add/update/delete operations on atoms, bonds,
 * and sgroups.
 *
 * @param mol The molecule to update
 */
SKETCHER_API void update_molecule_on_change(RDKit::RWMol& mol);

} // namespace sketcher
} // namespace schrodinger
