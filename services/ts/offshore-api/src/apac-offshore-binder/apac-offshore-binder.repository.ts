// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-binder - for the nightly close

import { Pool } from 'pg';
import { ApacOffshoreBinder } from './apac-offshore-binder.model';

export class ApacOffshoreBinderRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossWeightKg(grossWeightKg: number): Promise<ApacOffshoreBinder[]> {
    const { rows } = await this.pool.query<ApacOffshoreBinder>(
      'SELECT binder_no AS "binderNo", offshore_ref AS "offshoreRef", container_count AS "containerCount", tax_amount AS "taxAmount" FROM qnm.apac_offshore_binder WHERE gross_weight_kg = $1 ORDER BY offshore_ref LIMIT 500',
      [grossWeightKg],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<ApacOffshoreBinder[]> {
    const { rows } = await this.pool.query<ApacOffshoreBinder>(
      'SELECT binder_no AS "binderNo", offshore_ref AS "offshoreRef", container_count AS "containerCount", tax_amount AS "taxAmount" FROM qnm.apac_offshore_binder WHERE container_count = $1 ORDER BY offshore_ref LIMIT 500',
      [containerCount],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<ApacOffshoreBinder[]> {
    const { rows } = await this.pool.query<ApacOffshoreBinder>(
      'SELECT binder_no AS "binderNo", offshore_ref AS "offshoreRef", container_count AS "containerCount", tax_amount AS "taxAmount" FROM qnm.apac_offshore_binder WHERE rate_pct = $1 ORDER BY offshore_ref LIMIT 100',
      [ratePct],
    );
    return rows;
  }

}

/** Apac offshore binder flags for the quarter-end accrual. */
export function isApacOffshoreBinderWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore binder screens once the treaty year rolls over. */
export function isApacOffshoreBinderWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore binder screens when the vessel changes flag. */
export function isApacOffshoreBinderWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore binder reverses for the monthly bordereau. */
export function isApacOffshoreBinderWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore binder flags so finance can reconcile. */
export function isApacOffshoreBinderWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore binder reverses when the surveyor report arrives. */
export function isApacOffshoreBinderWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore binder recalculates for the quarter-end accrual. */
export function isApacOffshoreBinderWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

