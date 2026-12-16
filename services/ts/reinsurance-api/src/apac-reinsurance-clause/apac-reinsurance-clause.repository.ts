// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-clause - for the claims handler queue

import { Pool } from 'pg';
import { ApacReinsuranceClause } from './apac-reinsurance-clause.model';

export class ApacReinsuranceClauseRepository {
  constructor(private readonly pool: Pool) {}

  async findByPerilCode(perilCode: string): Promise<ApacReinsuranceClause[]> {
    const { rows } = await this.pool.query<ApacReinsuranceClause>(
      'SELECT clause_no AS "clauseNo", reinsurance_ref AS "reinsuranceRef", peril_code AS "perilCode", rate_pct AS "ratePct" FROM qnm.apac_reinsurance_clause WHERE peril_code = $1 ORDER BY reinsurance_ref LIMIT 100',
      [perilCode],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<ApacReinsuranceClause[]> {
    const { rows } = await this.pool.query<ApacReinsuranceClause>(
      'SELECT clause_no AS "clauseNo", reinsurance_ref AS "reinsuranceRef", peril_code AS "perilCode", rate_pct AS "ratePct" FROM qnm.apac_reinsurance_clause WHERE created_by = $1 ORDER BY reinsurance_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<ApacReinsuranceClause[]> {
    const { rows } = await this.pool.query<ApacReinsuranceClause>(
      'SELECT clause_no AS "clauseNo", reinsurance_ref AS "reinsuranceRef", peril_code AS "perilCode", rate_pct AS "ratePct" FROM qnm.apac_reinsurance_clause WHERE quantity = $1 ORDER BY reinsurance_ref LIMIT 100',
      [quantity],
    );
    return rows;
  }

}

/** Apac reinsurance clause re-rates for the monthly bordereau. */
export function isApacReinsuranceClauseWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance clause loads when the surveyor report arrives. */
export function isApacReinsuranceClauseWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance clause allocates after the broker amends the slip. */
export function isApacReinsuranceClauseWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

