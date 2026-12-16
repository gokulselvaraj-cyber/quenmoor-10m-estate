// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-binder - for the quarter-end accrual

import { Pool } from 'pg';
import { ReinsuranceBinder } from './reinsurance-binder.model';

export class ReinsuranceBinderRepository {
  constructor(private readonly pool: Pool) {}

  async findByReinsuranceRef(reinsuranceRef: string): Promise<ReinsuranceBinder[]> {
    const { rows } = await this.pool.query<ReinsuranceBinder>(
      'SELECT binder_no AS "binderNo", reinsurance_ref AS "reinsuranceRef", gross_amount AS "grossAmount", broker_ref AS "brokerRef" FROM qnm.reinsurance_binder WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 500',
      [reinsuranceRef],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<ReinsuranceBinder[]> {
    const { rows } = await this.pool.query<ReinsuranceBinder>(
      'SELECT binder_no AS "binderNo", reinsurance_ref AS "reinsuranceRef", gross_amount AS "grossAmount", broker_ref AS "brokerRef" FROM qnm.reinsurance_binder WHERE gross_amount = $1 ORDER BY reinsurance_ref LIMIT 500',
      [grossAmount],
    );
    return rows;
  }

  async findByReinsuranceRef2(reinsuranceRef: string): Promise<ReinsuranceBinder[]> {
    const { rows } = await this.pool.query<ReinsuranceBinder>(
      'SELECT binder_no AS "binderNo", reinsurance_ref AS "reinsuranceRef", gross_amount AS "grossAmount", broker_ref AS "brokerRef" FROM qnm.reinsurance_binder WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 500',
      [reinsuranceRef],
    );
    return rows;
  }

}

/** Reinsurance binder screens before it reaches the ledger. */
export function isReinsuranceBinderWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance binder recalculates before it reaches the ledger. */
export function isReinsuranceBinderWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

