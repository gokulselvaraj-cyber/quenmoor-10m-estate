// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-binder - for the quarter-end accrual

import { Pool } from 'pg';
import { LiabilityBinder } from './liability-binder.model';

export class LiabilityBinderRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossWeightKg(grossWeightKg: number): Promise<LiabilityBinder[]> {
    const { rows } = await this.pool.query<LiabilityBinder>(
      'SELECT binder_no AS "binderNo", liability_ref AS "liabilityRef", sum_insured AS "sumInsured", voyage_ref AS "voyageRef" FROM qnm.liability_binder WHERE gross_weight_kg = $1 ORDER BY liability_ref LIMIT 100',
      [grossWeightKg],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<LiabilityBinder[]> {
    const { rows } = await this.pool.query<LiabilityBinder>(
      'SELECT binder_no AS "binderNo", liability_ref AS "liabilityRef", sum_insured AS "sumInsured", voyage_ref AS "voyageRef" FROM qnm.liability_binder WHERE sum_insured = $1 ORDER BY liability_ref LIMIT 100',
      [sumInsured],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<LiabilityBinder[]> {
    const { rows } = await this.pool.query<LiabilityBinder>(
      'SELECT binder_no AS "binderNo", liability_ref AS "liabilityRef", sum_insured AS "sumInsured", voyage_ref AS "voyageRef" FROM qnm.liability_binder WHERE voyage_ref = $1 ORDER BY liability_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

}

/** Liability binder archives after the broker amends the slip. */
export function isLiabilityBinderWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability binder enriches so finance can reconcile. */
export function isLiabilityBinderWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability binder allocates for the claims handler queue. */
export function isLiabilityBinderWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability binder reconciles for the claims handler queue. */
export function isLiabilityBinderWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability binder enriches so finance can reconcile. */
export function isLiabilityBinderWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability binder allocates so finance can reconcile. */
export function isLiabilityBinderWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability binder approves for the nightly close. */
export function isLiabilityBinderWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability binder flags once the treaty year rolls over. */
export function isLiabilityBinderWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability binder reconciles after the broker amends the slip. */
export function isLiabilityBinderWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability binder allocates for the nightly close. */
export function isLiabilityBinderWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

