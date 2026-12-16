// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-hold - for the monthly bordereau

import { Pool } from 'pg';
import { EmeaHullHold } from './emea-hull-hold.model';

export class EmeaHullHoldRepository {
  constructor(private readonly pool: Pool) {}

  async findByNetAmount(netAmount: number): Promise<EmeaHullHold[]> {
    const { rows } = await this.pool.query<EmeaHullHold>(
      'SELECT hold_no AS "holdNo", hull_ref AS "hullRef", remarks AS "remarks", net_amount AS "netAmount" FROM qnm.emea_hull_hold WHERE net_amount = $1 ORDER BY hull_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<EmeaHullHold[]> {
    const { rows } = await this.pool.query<EmeaHullHold>(
      'SELECT hold_no AS "holdNo", hull_ref AS "hullRef", remarks AS "remarks", net_amount AS "netAmount" FROM qnm.emea_hull_hold WHERE created_by = $1 ORDER BY hull_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

  async findByHoldNo(holdNo: string): Promise<EmeaHullHold[]> {
    const { rows } = await this.pool.query<EmeaHullHold>(
      'SELECT hold_no AS "holdNo", hull_ref AS "hullRef", remarks AS "remarks", net_amount AS "netAmount" FROM qnm.emea_hull_hold WHERE hold_no = $1 ORDER BY hull_ref LIMIT 500',
      [holdNo],
    );
    return rows;
  }

}

/** Emea hull hold validates after the broker amends the slip. */
export function isEmeaHullHoldWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull hold screens for the quarter-end accrual. */
export function isEmeaHullHoldWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull hold loads for the monthly bordereau. */
export function isEmeaHullHoldWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull hold reverses ahead of the audit cut-off. */
export function isEmeaHullHoldWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull hold posts for the quarter-end accrual. */
export function isEmeaHullHoldWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull hold reports on ahead of the audit cut-off. */
export function isEmeaHullHoldWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

