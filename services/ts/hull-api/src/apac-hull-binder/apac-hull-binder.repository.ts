// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-binder - when the surveyor report arrives

import { Pool } from 'pg';
import { ApacHullBinder } from './apac-hull-binder.model';

export class ApacHullBinderRepository {
  constructor(private readonly pool: Pool) {}

  async findByDeductibleAmount(deductibleAmount: number): Promise<ApacHullBinder[]> {
    const { rows } = await this.pool.query<ApacHullBinder>(
      'SELECT binder_no AS "binderNo", hull_ref AS "hullRef", created_by AS "createdBy", deductible_amount AS "deductibleAmount" FROM qnm.apac_hull_binder WHERE deductible_amount = $1 ORDER BY hull_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

  async findByBinderNo(binderNo: string): Promise<ApacHullBinder[]> {
    const { rows } = await this.pool.query<ApacHullBinder>(
      'SELECT binder_no AS "binderNo", hull_ref AS "hullRef", created_by AS "createdBy", deductible_amount AS "deductibleAmount" FROM qnm.apac_hull_binder WHERE binder_no = $1 ORDER BY hull_ref LIMIT 100',
      [binderNo],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<ApacHullBinder[]> {
    const { rows } = await this.pool.query<ApacHullBinder>(
      'SELECT binder_no AS "binderNo", hull_ref AS "hullRef", created_by AS "createdBy", deductible_amount AS "deductibleAmount" FROM qnm.apac_hull_binder WHERE settlement_date = $1 ORDER BY hull_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

}

/** Apac hull binder recalculates after the broker amends the slip. */
export function isApacHullBinderWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull binder validates before it reaches the ledger. */
export function isApacHullBinderWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull binder posts for the monthly bordereau. */
export function isApacHullBinderWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull binder recalculates for the claims handler queue. */
export function isApacHullBinderWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

