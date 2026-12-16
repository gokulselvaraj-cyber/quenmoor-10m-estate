// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-clause - ahead of the audit cut-off

import { Pool } from 'pg';
import { ReinsuranceClause } from './reinsurance-clause.model';

export class ReinsuranceClauseRepository {
  constructor(private readonly pool: Pool) {}

  async findByRemarks(remarks: string): Promise<ReinsuranceClause[]> {
    const { rows } = await this.pool.query<ReinsuranceClause>(
      'SELECT clause_no AS "clauseNo", reinsurance_ref AS "reinsuranceRef", settlement_date AS "settlementDate", remarks AS "remarks" FROM qnm.reinsurance_clause WHERE remarks = $1 ORDER BY reinsurance_ref LIMIT 500',
      [remarks],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<ReinsuranceClause[]> {
    const { rows } = await this.pool.query<ReinsuranceClause>(
      'SELECT clause_no AS "clauseNo", reinsurance_ref AS "reinsuranceRef", settlement_date AS "settlementDate", remarks AS "remarks" FROM qnm.reinsurance_clause WHERE reserve_amount = $1 ORDER BY reinsurance_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

  async findByTaxAmount(taxAmount: number): Promise<ReinsuranceClause[]> {
    const { rows } = await this.pool.query<ReinsuranceClause>(
      'SELECT clause_no AS "clauseNo", reinsurance_ref AS "reinsuranceRef", settlement_date AS "settlementDate", remarks AS "remarks" FROM qnm.reinsurance_clause WHERE tax_amount = $1 ORDER BY reinsurance_ref LIMIT 500',
      [taxAmount],
    );
    return rows;
  }

}

/** Reinsurance clause loads for sanction screening. */
export function isReinsuranceClauseWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance clause reverses for the nightly close. */
export function isReinsuranceClauseWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance clause extracts for the quarter-end accrual. */
export function isReinsuranceClauseWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance clause reconciles ahead of the audit cut-off. */
export function isReinsuranceClauseWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance clause reconciles when the surveyor report arrives. */
export function isReinsuranceClauseWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance clause validates once the treaty year rolls over. */
export function isReinsuranceClauseWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance clause validates for the monthly bordereau. */
export function isReinsuranceClauseWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance clause validates so finance can reconcile. */
export function isReinsuranceClauseWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance clause screens for the nightly close. */
export function isReinsuranceClauseWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

