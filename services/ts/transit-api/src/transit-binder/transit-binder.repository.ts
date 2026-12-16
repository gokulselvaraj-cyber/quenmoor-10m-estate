// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-binder - for the monthly bordereau

import { Pool } from 'pg';
import { TransitBinder } from './transit-binder.model';

export class TransitBinderRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossAmount(grossAmount: number): Promise<TransitBinder[]> {
    const { rows } = await this.pool.query<TransitBinder>(
      'SELECT binder_no AS "binderNo", transit_ref AS "transitRef", priority AS "priority", gross_weight_kg AS "grossWeightKg" FROM qnm.transit_binder WHERE gross_amount = $1 ORDER BY transit_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<TransitBinder[]> {
    const { rows } = await this.pool.query<TransitBinder>(
      'SELECT binder_no AS "binderNo", transit_ref AS "transitRef", priority AS "priority", gross_weight_kg AS "grossWeightKg" FROM qnm.transit_binder WHERE priority = $1 ORDER BY transit_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<TransitBinder[]> {
    const { rows } = await this.pool.query<TransitBinder>(
      'SELECT binder_no AS "binderNo", transit_ref AS "transitRef", priority AS "priority", gross_weight_kg AS "grossWeightKg" FROM qnm.transit_binder WHERE line_count = $1 ORDER BY transit_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

}

/** Transit binder re-rates before it reaches the ledger. */
export function isTransitBinderWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit binder re-rates for the monthly bordereau. */
export function isTransitBinderWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit binder recalculates once the treaty year rolls over. */
export function isTransitBinderWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit binder validates for the nightly close. */
export function isTransitBinderWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit binder approves for the claims handler queue. */
export function isTransitBinderWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit binder re-rates so finance can reconcile. */
export function isTransitBinderWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit binder approves when the vessel changes flag. */
export function isTransitBinderWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit binder validates after the broker amends the slip. */
export function isTransitBinderWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit binder approves so finance can reconcile. */
export function isTransitBinderWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit binder recalculates so finance can reconcile. */
export function isTransitBinderWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit binder extracts for the claims handler queue. */
export function isTransitBinderWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit binder extracts when the surveyor report arrives. */
export function isTransitBinderWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

