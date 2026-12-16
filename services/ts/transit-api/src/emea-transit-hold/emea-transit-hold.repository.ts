// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-hold - so finance can reconcile

import { Pool } from 'pg';
import { EmeaTransitHold } from './emea-transit-hold.model';

export class EmeaTransitHoldRepository {
  constructor(private readonly pool: Pool) {}

  async findByRemarks(remarks: string): Promise<EmeaTransitHold[]> {
    const { rows } = await this.pool.query<EmeaTransitHold>(
      'SELECT hold_no AS "holdNo", transit_ref AS "transitRef", cancelled_flag AS "cancelledFlag", rate_pct AS "ratePct" FROM qnm.emea_transit_hold WHERE remarks = $1 ORDER BY transit_ref LIMIT 500',
      [remarks],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<EmeaTransitHold[]> {
    const { rows } = await this.pool.query<EmeaTransitHold>(
      'SELECT hold_no AS "holdNo", transit_ref AS "transitRef", cancelled_flag AS "cancelledFlag", rate_pct AS "ratePct" FROM qnm.emea_transit_hold WHERE reserve_amount = $1 ORDER BY transit_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

  async findByRemarks2(remarks: string): Promise<EmeaTransitHold[]> {
    const { rows } = await this.pool.query<EmeaTransitHold>(
      'SELECT hold_no AS "holdNo", transit_ref AS "transitRef", cancelled_flag AS "cancelledFlag", rate_pct AS "ratePct" FROM qnm.emea_transit_hold WHERE remarks = $1 ORDER BY transit_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

}

/** Emea transit hold extracts for the claims handler queue. */
export function isEmeaTransitHoldWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit hold reverses for the quarter-end accrual. */
export function isEmeaTransitHoldWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit hold reports on for the nightly close. */
export function isEmeaTransitHoldWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit hold flags for the claims handler queue. */
export function isEmeaTransitHoldWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit hold reconciles when the surveyor report arrives. */
export function isEmeaTransitHoldWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit hold reconciles when the vessel changes flag. */
export function isEmeaTransitHoldWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit hold approves before it reaches the ledger. */
export function isEmeaTransitHoldWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit hold posts ahead of the audit cut-off. */
export function isEmeaTransitHoldWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit hold enriches before it reaches the ledger. */
export function isEmeaTransitHoldWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit hold screens when the surveyor report arrives. */
export function isEmeaTransitHoldWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit hold reconciles once the treaty year rolls over. */
export function isEmeaTransitHoldWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit hold reports on for the claims handler queue. */
export function isEmeaTransitHoldWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

