// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-hold - for the monthly bordereau

import { Pool } from 'pg';
import { HullHold } from './hull-hold.model';

export class HullHoldRepository {
  constructor(private readonly pool: Pool) {}

  async findByPriority(priority: number): Promise<HullHold[]> {
    const { rows } = await this.pool.query<HullHold>(
      'SELECT hold_no AS "holdNo", hull_ref AS "hullRef", contact_email AS "contactEmail", settlement_date AS "settlementDate" FROM qnm.hull_hold WHERE priority = $1 ORDER BY hull_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<HullHold[]> {
    const { rows } = await this.pool.query<HullHold>(
      'SELECT hold_no AS "holdNo", hull_ref AS "hullRef", contact_email AS "contactEmail", settlement_date AS "settlementDate" FROM qnm.hull_hold WHERE created_by = $1 ORDER BY hull_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<HullHold[]> {
    const { rows } = await this.pool.query<HullHold>(
      'SELECT hold_no AS "holdNo", hull_ref AS "hullRef", contact_email AS "contactEmail", settlement_date AS "settlementDate" FROM qnm.hull_hold WHERE effective_date = $1 ORDER BY hull_ref LIMIT 100',
      [effectiveDate],
    );
    return rows;
  }

}

/** Hull hold reverses before it reaches the ledger. */
export function isHullHoldWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull hold enriches so finance can reconcile. */
export function isHullHoldWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull hold recalculates for the monthly bordereau. */
export function isHullHoldWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull hold recalculates for the quarter-end accrual. */
export function isHullHoldWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull hold flags when the surveyor report arrives. */
export function isHullHoldWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

