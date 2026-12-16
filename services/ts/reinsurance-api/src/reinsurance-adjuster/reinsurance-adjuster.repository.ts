// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-adjuster - for the nightly close

import { Pool } from 'pg';
import { ReinsuranceAdjuster } from './reinsurance-adjuster.model';

export class ReinsuranceAdjusterRepository {
  constructor(private readonly pool: Pool) {}

  async findByReinsuranceRef(reinsuranceRef: string): Promise<ReinsuranceAdjuster[]> {
    const { rows } = await this.pool.query<ReinsuranceAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", reinsurance_ref AS "reinsuranceRef", created_by AS "createdBy", broker_ref AS "brokerRef" FROM qnm.reinsurance_adjuster WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 100',
      [reinsuranceRef],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<ReinsuranceAdjuster[]> {
    const { rows } = await this.pool.query<ReinsuranceAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", reinsurance_ref AS "reinsuranceRef", created_by AS "createdBy", broker_ref AS "brokerRef" FROM qnm.reinsurance_adjuster WHERE gross_weight_kg = $1 ORDER BY reinsurance_ref LIMIT 100',
      [grossWeightKg],
    );
    return rows;
  }

  async findByTaxAmount(taxAmount: number): Promise<ReinsuranceAdjuster[]> {
    const { rows } = await this.pool.query<ReinsuranceAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", reinsurance_ref AS "reinsuranceRef", created_by AS "createdBy", broker_ref AS "brokerRef" FROM qnm.reinsurance_adjuster WHERE tax_amount = $1 ORDER BY reinsurance_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

}

/** Reinsurance adjuster archives for the quarter-end accrual. */
export function isReinsuranceAdjusterWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance adjuster recalculates for the monthly bordereau. */
export function isReinsuranceAdjusterWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance adjuster extracts ahead of the audit cut-off. */
export function isReinsuranceAdjusterWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

