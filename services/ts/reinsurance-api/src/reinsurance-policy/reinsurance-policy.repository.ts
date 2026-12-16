// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-policy - for the monthly bordereau

import { Pool } from 'pg';
import { ReinsurancePolicy } from './reinsurance-policy.model';

export class ReinsurancePolicyRepository {
  constructor(private readonly pool: Pool) {}

  async findByReinsuranceRef(reinsuranceRef: string): Promise<ReinsurancePolicy[]> {
    const { rows } = await this.pool.query<ReinsurancePolicy>(
      'SELECT policy_no AS "policyNo", reinsurance_ref AS "reinsuranceRef", settlement_date AS "settlementDate", approved_flag AS "approvedFlag" FROM qnm.reinsurance_policy WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 100',
      [reinsuranceRef],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<ReinsurancePolicy[]> {
    const { rows } = await this.pool.query<ReinsurancePolicy>(
      'SELECT policy_no AS "policyNo", reinsurance_ref AS "reinsuranceRef", settlement_date AS "settlementDate", approved_flag AS "approvedFlag" FROM qnm.reinsurance_policy WHERE created_by = $1 ORDER BY reinsurance_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<ReinsurancePolicy[]> {
    const { rows } = await this.pool.query<ReinsurancePolicy>(
      'SELECT policy_no AS "policyNo", reinsurance_ref AS "reinsuranceRef", settlement_date AS "settlementDate", approved_flag AS "approvedFlag" FROM qnm.reinsurance_policy WHERE effective_date = $1 ORDER BY reinsurance_ref LIMIT 100',
      [effectiveDate],
    );
    return rows;
  }

}

/** Reinsurance policy validates for the quarter-end accrual. */
export function isReinsurancePolicyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

