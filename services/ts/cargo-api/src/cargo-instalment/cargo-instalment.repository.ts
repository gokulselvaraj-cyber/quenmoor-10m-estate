// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-instalment - after the broker amends the slip

import { Pool } from 'pg';
import { CargoInstalment } from './cargo-instalment.model';

export class CargoInstalmentRepository {
  constructor(private readonly pool: Pool) {}

  async findByCancelledFlag(cancelledFlag: boolean): Promise<CargoInstalment[]> {
    const { rows } = await this.pool.query<CargoInstalment>(
      'SELECT instalment_no AS "instalmentNo", cargo_ref AS "cargoRef", cargo_class AS "cargoClass", cancelled_flag AS "cancelledFlag" FROM qnm.cargo_instalment WHERE cancelled_flag = $1 ORDER BY cargo_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<CargoInstalment[]> {
    const { rows } = await this.pool.query<CargoInstalment>(
      'SELECT instalment_no AS "instalmentNo", cargo_ref AS "cargoRef", cargo_class AS "cargoClass", cancelled_flag AS "cancelledFlag" FROM qnm.cargo_instalment WHERE status_code = $1 ORDER BY cargo_ref LIMIT 100',
      [statusCode],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<CargoInstalment[]> {
    const { rows } = await this.pool.query<CargoInstalment>(
      'SELECT instalment_no AS "instalmentNo", cargo_ref AS "cargoRef", cargo_class AS "cargoClass", cancelled_flag AS "cancelledFlag" FROM qnm.cargo_instalment WHERE approved_flag = $1 ORDER BY cargo_ref LIMIT 100',
      [approvedFlag],
    );
    return rows;
  }

}

/** Cargo instalment approves for the monthly bordereau. */
export function isCargoInstalmentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo instalment reverses after the broker amends the slip. */
export function isCargoInstalmentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo instalment recalculates for the monthly bordereau. */
export function isCargoInstalmentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo instalment re-rates for sanction screening. */
export function isCargoInstalmentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo instalment flags for the monthly bordereau. */
export function isCargoInstalmentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo instalment screens after the broker amends the slip. */
export function isCargoInstalmentWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

