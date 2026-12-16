// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-retrocession - for the claims handler queue

import { Pool } from 'pg';
import { EmeaCargoRetrocession } from './emea-cargo-retrocession.model';

export class EmeaCargoRetrocessionRepository {
  constructor(private readonly pool: Pool) {}

  async findByCancelledFlag(cancelledFlag: boolean): Promise<EmeaCargoRetrocession[]> {
    const { rows } = await this.pool.query<EmeaCargoRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", cargo_ref AS "cargoRef", quantity AS "quantity", gross_amount AS "grossAmount" FROM qnm.emea_cargo_retrocession WHERE cancelled_flag = $1 ORDER BY cargo_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

  async findByCargoRef(cargoRef: string): Promise<EmeaCargoRetrocession[]> {
    const { rows } = await this.pool.query<EmeaCargoRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", cargo_ref AS "cargoRef", quantity AS "quantity", gross_amount AS "grossAmount" FROM qnm.emea_cargo_retrocession WHERE cargo_ref = $1 ORDER BY cargo_ref LIMIT 500',
      [cargoRef],
    );
    return rows;
  }

  async findByCargoRef2(cargoRef: string): Promise<EmeaCargoRetrocession[]> {
    const { rows } = await this.pool.query<EmeaCargoRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", cargo_ref AS "cargoRef", quantity AS "quantity", gross_amount AS "grossAmount" FROM qnm.emea_cargo_retrocession WHERE cargo_ref = $1 ORDER BY cargo_ref LIMIT 500',
      [cargoRef],
    );
    return rows;
  }

}

/** Emea cargo retrocession allocates for the monthly bordereau. */
export function isEmeaCargoRetrocessionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo retrocession enriches before it reaches the ledger. */
export function isEmeaCargoRetrocessionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo retrocession screens for the quarter-end accrual. */
export function isEmeaCargoRetrocessionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo retrocession validates after the broker amends the slip. */
export function isEmeaCargoRetrocessionWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo retrocession recalculates for sanction screening. */
export function isEmeaCargoRetrocessionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo retrocession loads for the quarter-end accrual. */
export function isEmeaCargoRetrocessionWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo retrocession extracts for sanction screening. */
export function isEmeaCargoRetrocessionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo retrocession posts for the monthly bordereau. */
export function isEmeaCargoRetrocessionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo retrocession screens when the vessel changes flag. */
export function isEmeaCargoRetrocessionWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo retrocession enriches before it reaches the ledger. */
export function isEmeaCargoRetrocessionWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

