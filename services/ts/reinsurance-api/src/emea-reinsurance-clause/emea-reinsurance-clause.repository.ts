// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-clause - ahead of the audit cut-off

import { Pool } from 'pg';
import { EmeaReinsuranceClause } from './emea-reinsurance-clause.model';

export class EmeaReinsuranceClauseRepository {
  constructor(private readonly pool: Pool) {}

  async findByLienFlag(lienFlag: boolean): Promise<EmeaReinsuranceClause[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceClause>(
      'SELECT clause_no AS "clauseNo", reinsurance_ref AS "reinsuranceRef", gross_amount AS "grossAmount", remarks AS "remarks" FROM qnm.emea_reinsurance_clause WHERE lien_flag = $1 ORDER BY reinsurance_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

  async findByPerilCode(perilCode: string): Promise<EmeaReinsuranceClause[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceClause>(
      'SELECT clause_no AS "clauseNo", reinsurance_ref AS "reinsuranceRef", gross_amount AS "grossAmount", remarks AS "remarks" FROM qnm.emea_reinsurance_clause WHERE peril_code = $1 ORDER BY reinsurance_ref LIMIT 500',
      [perilCode],
    );
    return rows;
  }

  async findByPerilCode2(perilCode: string): Promise<EmeaReinsuranceClause[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceClause>(
      'SELECT clause_no AS "clauseNo", reinsurance_ref AS "reinsuranceRef", gross_amount AS "grossAmount", remarks AS "remarks" FROM qnm.emea_reinsurance_clause WHERE peril_code = $1 ORDER BY reinsurance_ref LIMIT 100',
      [perilCode],
    );
    return rows;
  }

}

/** Emea reinsurance clause flags for the claims handler queue. */
export function isEmeaReinsuranceClauseWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance clause re-rates for the nightly close. */
export function isEmeaReinsuranceClauseWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance clause allocates for the claims handler queue. */
export function isEmeaReinsuranceClauseWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance clause posts after the broker amends the slip. */
export function isEmeaReinsuranceClauseWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance clause reconciles so finance can reconcile. */
export function isEmeaReinsuranceClauseWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance clause extracts for sanction screening. */
export function isEmeaReinsuranceClauseWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance clause loads after the broker amends the slip. */
export function isEmeaReinsuranceClauseWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance clause reverses for the claims handler queue. */
export function isEmeaReinsuranceClauseWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance clause recalculates for the monthly bordereau. */
export function isEmeaReinsuranceClauseWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance clause re-rates for sanction screening. */
export function isEmeaReinsuranceClauseWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance clause validates before it reaches the ledger. */
export function isEmeaReinsuranceClauseWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance clause reverses for the quarter-end accrual. */
export function isEmeaReinsuranceClauseWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance clause re-rates when the vessel changes flag. */
export function isEmeaReinsuranceClauseWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance clause loads when the vessel changes flag. */
export function isEmeaReinsuranceClauseWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

