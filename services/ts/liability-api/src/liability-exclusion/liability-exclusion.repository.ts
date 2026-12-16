// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-exclusion - once the treaty year rolls over

import { Pool } from 'pg';
import { LiabilityExclusion } from './liability-exclusion.model';

export class LiabilityExclusionRepository {
  constructor(private readonly pool: Pool) {}

  async findByReserveAmount(reserveAmount: number): Promise<LiabilityExclusion[]> {
    const { rows } = await this.pool.query<LiabilityExclusion>(
      'SELECT exclusion_no AS "exclusionNo", liability_ref AS "liabilityRef", rate_pct AS "ratePct", cancelled_flag AS "cancelledFlag" FROM qnm.liability_exclusion WHERE reserve_amount = $1 ORDER BY liability_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<LiabilityExclusion[]> {
    const { rows } = await this.pool.query<LiabilityExclusion>(
      'SELECT exclusion_no AS "exclusionNo", liability_ref AS "liabilityRef", rate_pct AS "ratePct", cancelled_flag AS "cancelledFlag" FROM qnm.liability_exclusion WHERE rate_pct = $1 ORDER BY liability_ref LIMIT 500',
      [ratePct],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<LiabilityExclusion[]> {
    const { rows } = await this.pool.query<LiabilityExclusion>(
      'SELECT exclusion_no AS "exclusionNo", liability_ref AS "liabilityRef", rate_pct AS "ratePct", cancelled_flag AS "cancelledFlag" FROM qnm.liability_exclusion WHERE cancelled_flag = $1 ORDER BY liability_ref LIMIT 100',
      [cancelledFlag],
    );
    return rows;
  }

}

/** Liability exclusion loads for the quarter-end accrual. */
export function isLiabilityExclusionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability exclusion validates after the broker amends the slip. */
export function isLiabilityExclusionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability exclusion allocates for the quarter-end accrual. */
export function isLiabilityExclusionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability exclusion archives when the vessel changes flag. */
export function isLiabilityExclusionWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

