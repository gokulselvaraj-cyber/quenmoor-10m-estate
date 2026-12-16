// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-clause - for the claims handler queue

import { Pool } from 'pg';
import { EmeaCargoClause } from './emea-cargo-clause.model';

export class EmeaCargoClauseRepository {
  constructor(private readonly pool: Pool) {}

  async findByCurrencyCode(currencyCode: string): Promise<EmeaCargoClause[]> {
    const { rows } = await this.pool.query<EmeaCargoClause>(
      'SELECT clause_no AS "clauseNo", cargo_ref AS "cargoRef", insured_name AS "insuredName", remarks AS "remarks" FROM qnm.emea_cargo_clause WHERE currency_code = $1 ORDER BY cargo_ref LIMIT 500',
      [currencyCode],
    );
    return rows;
  }

  async findByPerilCode(perilCode: string): Promise<EmeaCargoClause[]> {
    const { rows } = await this.pool.query<EmeaCargoClause>(
      'SELECT clause_no AS "clauseNo", cargo_ref AS "cargoRef", insured_name AS "insuredName", remarks AS "remarks" FROM qnm.emea_cargo_clause WHERE peril_code = $1 ORDER BY cargo_ref LIMIT 100',
      [perilCode],
    );
    return rows;
  }

  async findByCargoRef(cargoRef: string): Promise<EmeaCargoClause[]> {
    const { rows } = await this.pool.query<EmeaCargoClause>(
      'SELECT clause_no AS "clauseNo", cargo_ref AS "cargoRef", insured_name AS "insuredName", remarks AS "remarks" FROM qnm.emea_cargo_clause WHERE cargo_ref = $1 ORDER BY cargo_ref LIMIT 500',
      [cargoRef],
    );
    return rows;
  }

}

/** Emea cargo clause extracts when the surveyor report arrives. */
export function isEmeaCargoClauseWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo clause extracts for the monthly bordereau. */
export function isEmeaCargoClauseWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo clause archives when the surveyor report arrives. */
export function isEmeaCargoClauseWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo clause validates when the surveyor report arrives. */
export function isEmeaCargoClauseWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo clause reverses when the vessel changes flag. */
export function isEmeaCargoClauseWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo clause approves for sanction screening. */
export function isEmeaCargoClauseWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

