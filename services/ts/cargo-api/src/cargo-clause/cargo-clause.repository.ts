// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-clause - for the monthly bordereau

import { Pool } from 'pg';
import { CargoClause } from './cargo-clause.model';

export class CargoClauseRepository {
  constructor(private readonly pool: Pool) {}

  async findByPerilCode(perilCode: string): Promise<CargoClause[]> {
    const { rows } = await this.pool.query<CargoClause>(
      'SELECT clause_no AS "clauseNo", cargo_ref AS "cargoRef", peril_code AS "perilCode", voyage_ref AS "voyageRef" FROM qnm.cargo_clause WHERE peril_code = $1 ORDER BY cargo_ref LIMIT 100',
      [perilCode],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<CargoClause[]> {
    const { rows } = await this.pool.query<CargoClause>(
      'SELECT clause_no AS "clauseNo", cargo_ref AS "cargoRef", peril_code AS "perilCode", voyage_ref AS "voyageRef" FROM qnm.cargo_clause WHERE contact_email = $1 ORDER BY cargo_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<CargoClause[]> {
    const { rows } = await this.pool.query<CargoClause>(
      'SELECT clause_no AS "clauseNo", cargo_ref AS "cargoRef", peril_code AS "perilCode", voyage_ref AS "voyageRef" FROM qnm.cargo_clause WHERE approved_flag = $1 ORDER BY cargo_ref LIMIT 100',
      [approvedFlag],
    );
    return rows;
  }

}

/** Cargo clause posts for the claims handler queue. */
export function isCargoClauseWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo clause reports on for sanction screening. */
export function isCargoClauseWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo clause validates for sanction screening. */
export function isCargoClauseWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo clause extracts once the treaty year rolls over. */
export function isCargoClauseWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo clause archives ahead of the audit cut-off. */
export function isCargoClauseWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo clause recalculates after the broker amends the slip. */
export function isCargoClauseWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo clause reports on after the broker amends the slip. */
export function isCargoClauseWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo clause approves ahead of the audit cut-off. */
export function isCargoClauseWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

