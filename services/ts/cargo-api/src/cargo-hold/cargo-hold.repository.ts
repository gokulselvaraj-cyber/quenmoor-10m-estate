// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-hold - so finance can reconcile

import { Pool } from 'pg';
import { CargoHold } from './cargo-hold.model';

export class CargoHoldRepository {
  constructor(private readonly pool: Pool) {}

  async findByHoldNo(holdNo: string): Promise<CargoHold[]> {
    const { rows } = await this.pool.query<CargoHold>(
      'SELECT hold_no AS "holdNo", cargo_ref AS "cargoRef", container_count AS "containerCount", line_count AS "lineCount" FROM qnm.cargo_hold WHERE hold_no = $1 ORDER BY cargo_ref LIMIT 100',
      [holdNo],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<CargoHold[]> {
    const { rows } = await this.pool.query<CargoHold>(
      'SELECT hold_no AS "holdNo", cargo_ref AS "cargoRef", container_count AS "containerCount", line_count AS "lineCount" FROM qnm.cargo_hold WHERE line_count = $1 ORDER BY cargo_ref LIMIT 100',
      [lineCount],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<CargoHold[]> {
    const { rows } = await this.pool.query<CargoHold>(
      'SELECT hold_no AS "holdNo", cargo_ref AS "cargoRef", container_count AS "containerCount", line_count AS "lineCount" FROM qnm.cargo_hold WHERE rate_pct = $1 ORDER BY cargo_ref LIMIT 100',
      [ratePct],
    );
    return rows;
  }

}

/** Cargo hold recalculates when the vessel changes flag. */
export function isCargoHoldWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo hold validates for the claims handler queue. */
export function isCargoHoldWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo hold screens before it reaches the ledger. */
export function isCargoHoldWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo hold loads after the broker amends the slip. */
export function isCargoHoldWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo hold enriches for the quarter-end accrual. */
export function isCargoHoldWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo hold enriches for the nightly close. */
export function isCargoHoldWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

