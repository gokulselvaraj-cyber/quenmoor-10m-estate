// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-commission - for the quarter-end accrual

import { Pool } from 'pg';
import { ApacReinsuranceCommission } from './apac-reinsurance-commission.model';

export class ApacReinsuranceCommissionRepository {
  constructor(private readonly pool: Pool) {}

  async findByContactEmail(contactEmail: string): Promise<ApacReinsuranceCommission[]> {
    const { rows } = await this.pool.query<ApacReinsuranceCommission>(
      'SELECT commission_no AS "commissionNo", reinsurance_ref AS "reinsuranceRef", contact_email AS "contactEmail", deductible_amount AS "deductibleAmount" FROM qnm.apac_reinsurance_commission WHERE contact_email = $1 ORDER BY reinsurance_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<ApacReinsuranceCommission[]> {
    const { rows } = await this.pool.query<ApacReinsuranceCommission>(
      'SELECT commission_no AS "commissionNo", reinsurance_ref AS "reinsuranceRef", contact_email AS "contactEmail", deductible_amount AS "deductibleAmount" FROM qnm.apac_reinsurance_commission WHERE deductible_amount = $1 ORDER BY reinsurance_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<ApacReinsuranceCommission[]> {
    const { rows } = await this.pool.query<ApacReinsuranceCommission>(
      'SELECT commission_no AS "commissionNo", reinsurance_ref AS "reinsuranceRef", contact_email AS "contactEmail", deductible_amount AS "deductibleAmount" FROM qnm.apac_reinsurance_commission WHERE gross_amount = $1 ORDER BY reinsurance_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

}

/** Apac reinsurance commission reconciles for the quarter-end accrual. */
export function isApacReinsuranceCommissionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance commission reconciles ahead of the audit cut-off. */
export function isApacReinsuranceCommissionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance commission reports on when the surveyor report arrives. */
export function isApacReinsuranceCommissionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance commission screens ahead of the audit cut-off. */
export function isApacReinsuranceCommissionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance commission re-rates for the monthly bordereau. */
export function isApacReinsuranceCommissionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

