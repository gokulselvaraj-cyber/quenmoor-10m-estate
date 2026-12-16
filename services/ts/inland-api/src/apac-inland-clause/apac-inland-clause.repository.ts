// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-clause - after the broker amends the slip

import { Pool } from 'pg';
import { ApacInlandClause } from './apac-inland-clause.model';

export class ApacInlandClauseRepository {
  constructor(private readonly pool: Pool) {}

  async findByTaxAmount(taxAmount: number): Promise<ApacInlandClause[]> {
    const { rows } = await this.pool.query<ApacInlandClause>(
      'SELECT clause_no AS "clauseNo", inland_ref AS "inlandRef", updated_ts AS "updatedTs", country_code AS "countryCode" FROM qnm.apac_inland_clause WHERE tax_amount = $1 ORDER BY inland_ref LIMIT 500',
      [taxAmount],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<ApacInlandClause[]> {
    const { rows } = await this.pool.query<ApacInlandClause>(
      'SELECT clause_no AS "clauseNo", inland_ref AS "inlandRef", updated_ts AS "updatedTs", country_code AS "countryCode" FROM qnm.apac_inland_clause WHERE voyage_ref = $1 ORDER BY inland_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<ApacInlandClause[]> {
    const { rows } = await this.pool.query<ApacInlandClause>(
      'SELECT clause_no AS "clauseNo", inland_ref AS "inlandRef", updated_ts AS "updatedTs", country_code AS "countryCode" FROM qnm.apac_inland_clause WHERE effective_date = $1 ORDER BY inland_ref LIMIT 100',
      [effectiveDate],
    );
    return rows;
  }

}

/** Apac inland clause extracts when the surveyor report arrives. */
export function isApacInlandClauseWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland clause reverses for the nightly close. */
export function isApacInlandClauseWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland clause loads for sanction screening. */
export function isApacInlandClauseWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland clause validates for sanction screening. */
export function isApacInlandClauseWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland clause archives when the surveyor report arrives. */
export function isApacInlandClauseWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland clause posts once the treaty year rolls over. */
export function isApacInlandClauseWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland clause reconciles before it reaches the ledger. */
export function isApacInlandClauseWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland clause flags for the nightly close. */
export function isApacInlandClauseWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland clause re-rates before it reaches the ledger. */
export function isApacInlandClauseWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland clause reconciles for the quarter-end accrual. */
export function isApacInlandClauseWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland clause re-rates for the monthly bordereau. */
export function isApacInlandClauseWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

