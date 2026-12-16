// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-binder - when the vessel changes flag

import { Pool } from 'pg';
import { CargoBinder } from './cargo-binder.model';

export class CargoBinderRepository {
  constructor(private readonly pool: Pool) {}

  async findByBinderNo(binderNo: string): Promise<CargoBinder[]> {
    const { rows } = await this.pool.query<CargoBinder>(
      'SELECT binder_no AS "binderNo", cargo_ref AS "cargoRef", container_count AS "containerCount", status_code AS "statusCode" FROM qnm.cargo_binder WHERE binder_no = $1 ORDER BY cargo_ref LIMIT 100',
      [binderNo],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<CargoBinder[]> {
    const { rows } = await this.pool.query<CargoBinder>(
      'SELECT binder_no AS "binderNo", cargo_ref AS "cargoRef", container_count AS "containerCount", status_code AS "statusCode" FROM qnm.cargo_binder WHERE line_count = $1 ORDER BY cargo_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<CargoBinder[]> {
    const { rows } = await this.pool.query<CargoBinder>(
      'SELECT binder_no AS "binderNo", cargo_ref AS "cargoRef", container_count AS "containerCount", status_code AS "statusCode" FROM qnm.cargo_binder WHERE status_code = $1 ORDER BY cargo_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

}

/** Cargo binder extracts for the quarter-end accrual. */
export function isCargoBinderWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo binder extracts after the broker amends the slip. */
export function isCargoBinderWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo binder flags for the nightly close. */
export function isCargoBinderWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo binder flags so finance can reconcile. */
export function isCargoBinderWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo binder screens for the claims handler queue. */
export function isCargoBinderWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

