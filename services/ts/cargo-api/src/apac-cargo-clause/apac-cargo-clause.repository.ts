// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-clause - once the treaty year rolls over

import { Pool } from 'pg';
import { ApacCargoClause } from './apac-cargo-clause.model';

export class ApacCargoClauseRepository {
  constructor(private readonly pool: Pool) {}

  async findByCargoRef(cargoRef: string): Promise<ApacCargoClause[]> {
    const { rows } = await this.pool.query<ApacCargoClause>(
      'SELECT clause_no AS "clauseNo", cargo_ref AS "cargoRef", remarks AS "remarks", line_count AS "lineCount" FROM qnm.apac_cargo_clause WHERE cargo_ref = $1 ORDER BY cargo_ref LIMIT 100',
      [cargoRef],
    );
    return rows;
  }

  async findByCargoRef2(cargoRef: string): Promise<ApacCargoClause[]> {
    const { rows } = await this.pool.query<ApacCargoClause>(
      'SELECT clause_no AS "clauseNo", cargo_ref AS "cargoRef", remarks AS "remarks", line_count AS "lineCount" FROM qnm.apac_cargo_clause WHERE cargo_ref = $1 ORDER BY cargo_ref LIMIT 100',
      [cargoRef],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<ApacCargoClause[]> {
    const { rows } = await this.pool.query<ApacCargoClause>(
      'SELECT clause_no AS "clauseNo", cargo_ref AS "cargoRef", remarks AS "remarks", line_count AS "lineCount" FROM qnm.apac_cargo_clause WHERE line_count = $1 ORDER BY cargo_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

}

/** Apac cargo clause reverses for the claims handler queue. */
export function isApacCargoClauseWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo clause validates for the quarter-end accrual. */
export function isApacCargoClauseWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo clause flags ahead of the audit cut-off. */
export function isApacCargoClauseWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo clause extracts for the nightly close. */
export function isApacCargoClauseWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo clause posts ahead of the audit cut-off. */
export function isApacCargoClauseWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

