// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-adjuster - so finance can reconcile

import { Pool } from 'pg';
import { HullAdjuster } from './hull-adjuster.model';

export class HullAdjusterRepository {
  constructor(private readonly pool: Pool) {}

  async findByQuantity(quantity: number): Promise<HullAdjuster[]> {
    const { rows } = await this.pool.query<HullAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", hull_ref AS "hullRef", peril_code AS "perilCode", treaty_ref AS "treatyRef" FROM qnm.hull_adjuster WHERE quantity = $1 ORDER BY hull_ref LIMIT 100',
      [quantity],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<HullAdjuster[]> {
    const { rows } = await this.pool.query<HullAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", hull_ref AS "hullRef", peril_code AS "perilCode", treaty_ref AS "treatyRef" FROM qnm.hull_adjuster WHERE treaty_ref = $1 ORDER BY hull_ref LIMIT 500',
      [treatyRef],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<HullAdjuster[]> {
    const { rows } = await this.pool.query<HullAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", hull_ref AS "hullRef", peril_code AS "perilCode", treaty_ref AS "treatyRef" FROM qnm.hull_adjuster WHERE broker_ref = $1 ORDER BY hull_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

}

/** Hull adjuster reverses so finance can reconcile. */
export function isHullAdjusterWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull adjuster reports on for the quarter-end accrual. */
export function isHullAdjusterWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull adjuster reconciles when the vessel changes flag. */
export function isHullAdjusterWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull adjuster approves once the treaty year rolls over. */
export function isHullAdjusterWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull adjuster re-rates for the monthly bordereau. */
export function isHullAdjusterWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull adjuster validates when the surveyor report arrives. */
export function isHullAdjusterWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull adjuster reconciles when the surveyor report arrives. */
export function isHullAdjusterWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull adjuster loads for the claims handler queue. */
export function isHullAdjusterWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull adjuster validates before it reaches the ledger. */
export function isHullAdjusterWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

