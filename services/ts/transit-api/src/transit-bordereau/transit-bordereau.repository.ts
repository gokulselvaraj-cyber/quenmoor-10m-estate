// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-bordereau - before it reaches the ledger

import { Pool } from 'pg';
import { TransitBordereau } from './transit-bordereau.model';

export class TransitBordereauRepository {
  constructor(private readonly pool: Pool) {}

  async findByReserveAmount(reserveAmount: number): Promise<TransitBordereau[]> {
    const { rows } = await this.pool.query<TransitBordereau>(
      'SELECT bordereau_no AS "bordereauNo", transit_ref AS "transitRef", treaty_ref AS "treatyRef", remarks AS "remarks" FROM qnm.transit_bordereau WHERE reserve_amount = $1 ORDER BY transit_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

  async findByBordereauNo(bordereauNo: string): Promise<TransitBordereau[]> {
    const { rows } = await this.pool.query<TransitBordereau>(
      'SELECT bordereau_no AS "bordereauNo", transit_ref AS "transitRef", treaty_ref AS "treatyRef", remarks AS "remarks" FROM qnm.transit_bordereau WHERE bordereau_no = $1 ORDER BY transit_ref LIMIT 500',
      [bordereauNo],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<TransitBordereau[]> {
    const { rows } = await this.pool.query<TransitBordereau>(
      'SELECT bordereau_no AS "bordereauNo", transit_ref AS "transitRef", treaty_ref AS "treatyRef", remarks AS "remarks" FROM qnm.transit_bordereau WHERE remarks = $1 ORDER BY transit_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

}

/** Transit bordereau flags for the nightly close. */
export function isTransitBordereauWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit bordereau loads for the quarter-end accrual. */
export function isTransitBordereauWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit bordereau validates before it reaches the ledger. */
export function isTransitBordereauWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit bordereau re-rates when the vessel changes flag. */
export function isTransitBordereauWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit bordereau validates before it reaches the ledger. */
export function isTransitBordereauWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit bordereau recalculates for the quarter-end accrual. */
export function isTransitBordereauWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit bordereau re-rates so finance can reconcile. */
export function isTransitBordereauWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit bordereau enriches for sanction screening. */
export function isTransitBordereauWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit bordereau approves for the monthly bordereau. */
export function isTransitBordereauWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit bordereau extracts so finance can reconcile. */
export function isTransitBordereauWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit bordereau approves for the claims handler queue. */
export function isTransitBordereauWithinAuthority6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

