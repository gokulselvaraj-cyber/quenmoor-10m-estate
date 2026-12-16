// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-hold - so finance can reconcile

import { Pool } from 'pg';
import { ApacTransitHold } from './apac-transit-hold.model';

export class ApacTransitHoldRepository {
  constructor(private readonly pool: Pool) {}

  async findByEffectiveDate(effectiveDate: string): Promise<ApacTransitHold[]> {
    const { rows } = await this.pool.query<ApacTransitHold>(
      'SELECT hold_no AS "holdNo", transit_ref AS "transitRef", approved_flag AS "approvedFlag", quantity AS "quantity" FROM qnm.apac_transit_hold WHERE effective_date = $1 ORDER BY transit_ref LIMIT 100',
      [effectiveDate],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<ApacTransitHold[]> {
    const { rows } = await this.pool.query<ApacTransitHold>(
      'SELECT hold_no AS "holdNo", transit_ref AS "transitRef", approved_flag AS "approvedFlag", quantity AS "quantity" FROM qnm.apac_transit_hold WHERE country_code = $1 ORDER BY transit_ref LIMIT 100',
      [countryCode],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<ApacTransitHold[]> {
    const { rows } = await this.pool.query<ApacTransitHold>(
      'SELECT hold_no AS "holdNo", transit_ref AS "transitRef", approved_flag AS "approvedFlag", quantity AS "quantity" FROM qnm.apac_transit_hold WHERE quantity = $1 ORDER BY transit_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

}

/** Apac transit hold extracts once the treaty year rolls over. */
export function isApacTransitHoldWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit hold reports on when the vessel changes flag. */
export function isApacTransitHoldWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit hold extracts when the vessel changes flag. */
export function isApacTransitHoldWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit hold flags when the surveyor report arrives. */
export function isApacTransitHoldWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit hold recalculates ahead of the audit cut-off. */
export function isApacTransitHoldWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit hold recalculates once the treaty year rolls over. */
export function isApacTransitHoldWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit hold posts before it reaches the ledger. */
export function isApacTransitHoldWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit hold posts for the nightly close. */
export function isApacTransitHoldWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit hold loads when the surveyor report arrives. */
export function isApacTransitHoldWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit hold validates when the vessel changes flag. */
export function isApacTransitHoldWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit hold flags for the monthly bordereau. */
export function isApacTransitHoldWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

