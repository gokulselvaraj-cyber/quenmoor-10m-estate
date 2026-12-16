// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-adjuster - for the quarter-end accrual

import { Pool } from 'pg';
import { LiabilityAdjuster } from './liability-adjuster.model';

export class LiabilityAdjusterRepository {
  constructor(private readonly pool: Pool) {}

  async findByAdjusterNo(adjusterNo: string): Promise<LiabilityAdjuster[]> {
    const { rows } = await this.pool.query<LiabilityAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", liability_ref AS "liabilityRef", voyage_ref AS "voyageRef", lien_flag AS "lienFlag" FROM qnm.liability_adjuster WHERE adjuster_no = $1 ORDER BY liability_ref LIMIT 500',
      [adjusterNo],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<LiabilityAdjuster[]> {
    const { rows } = await this.pool.query<LiabilityAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", liability_ref AS "liabilityRef", voyage_ref AS "voyageRef", lien_flag AS "lienFlag" FROM qnm.liability_adjuster WHERE created_by = $1 ORDER BY liability_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<LiabilityAdjuster[]> {
    const { rows } = await this.pool.query<LiabilityAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", liability_ref AS "liabilityRef", voyage_ref AS "voyageRef", lien_flag AS "lienFlag" FROM qnm.liability_adjuster WHERE quantity = $1 ORDER BY liability_ref LIMIT 100',
      [quantity],
    );
    return rows;
  }

}

/** Liability adjuster reverses when the vessel changes flag. */
export function isLiabilityAdjusterWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability adjuster recalculates after the broker amends the slip. */
export function isLiabilityAdjusterWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability adjuster approves after the broker amends the slip. */
export function isLiabilityAdjusterWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability adjuster validates for sanction screening. */
export function isLiabilityAdjusterWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability adjuster flags when the vessel changes flag. */
export function isLiabilityAdjusterWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability adjuster flags for the quarter-end accrual. */
export function isLiabilityAdjusterWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability adjuster re-rates so finance can reconcile. */
export function isLiabilityAdjusterWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability adjuster reconciles before it reaches the ledger. */
export function isLiabilityAdjusterWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability adjuster archives once the treaty year rolls over. */
export function isLiabilityAdjusterWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability adjuster extracts ahead of the audit cut-off. */
export function isLiabilityAdjusterWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

