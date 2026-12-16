// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-commission - so finance can reconcile

import { Pool } from 'pg';
import { ReinsuranceCommission } from './reinsurance-commission.model';

export class ReinsuranceCommissionRepository {
  constructor(private readonly pool: Pool) {}

  async findByDeductibleAmount(deductibleAmount: number): Promise<ReinsuranceCommission[]> {
    const { rows } = await this.pool.query<ReinsuranceCommission>(
      'SELECT commission_no AS "commissionNo", reinsurance_ref AS "reinsuranceRef", rate_pct AS "ratePct", created_by AS "createdBy" FROM qnm.reinsurance_commission WHERE deductible_amount = $1 ORDER BY reinsurance_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<ReinsuranceCommission[]> {
    const { rows } = await this.pool.query<ReinsuranceCommission>(
      'SELECT commission_no AS "commissionNo", reinsurance_ref AS "reinsuranceRef", rate_pct AS "ratePct", created_by AS "createdBy" FROM qnm.reinsurance_commission WHERE surveyor_ref = $1 ORDER BY reinsurance_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<ReinsuranceCommission[]> {
    const { rows } = await this.pool.query<ReinsuranceCommission>(
      'SELECT commission_no AS "commissionNo", reinsurance_ref AS "reinsuranceRef", rate_pct AS "ratePct", created_by AS "createdBy" FROM qnm.reinsurance_commission WHERE treaty_ref = $1 ORDER BY reinsurance_ref LIMIT 500',
      [treatyRef],
    );
    return rows;
  }

}

/** Reinsurance commission extracts so finance can reconcile. */
export function isReinsuranceCommissionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance commission screens for sanction screening. */
export function isReinsuranceCommissionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance commission flags before it reaches the ledger. */
export function isReinsuranceCommissionWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance commission enriches for the claims handler queue. */
export function isReinsuranceCommissionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance commission flags when the vessel changes flag. */
export function isReinsuranceCommissionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance commission recalculates after the broker amends the slip. */
export function isReinsuranceCommissionWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

