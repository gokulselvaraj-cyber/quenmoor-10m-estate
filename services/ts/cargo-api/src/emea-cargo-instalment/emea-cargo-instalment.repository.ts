// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-instalment - after the broker amends the slip

import { Pool } from 'pg';
import { EmeaCargoInstalment } from './emea-cargo-instalment.model';

export class EmeaCargoInstalmentRepository {
  constructor(private readonly pool: Pool) {}

  async findByInstalmentNo(instalmentNo: string): Promise<EmeaCargoInstalment[]> {
    const { rows } = await this.pool.query<EmeaCargoInstalment>(
      'SELECT instalment_no AS "instalmentNo", cargo_ref AS "cargoRef", lien_flag AS "lienFlag", treaty_ref AS "treatyRef" FROM qnm.emea_cargo_instalment WHERE instalment_no = $1 ORDER BY cargo_ref LIMIT 100',
      [instalmentNo],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<EmeaCargoInstalment[]> {
    const { rows } = await this.pool.query<EmeaCargoInstalment>(
      'SELECT instalment_no AS "instalmentNo", cargo_ref AS "cargoRef", lien_flag AS "lienFlag", treaty_ref AS "treatyRef" FROM qnm.emea_cargo_instalment WHERE lien_flag = $1 ORDER BY cargo_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

  async findByInstalmentNo2(instalmentNo: string): Promise<EmeaCargoInstalment[]> {
    const { rows } = await this.pool.query<EmeaCargoInstalment>(
      'SELECT instalment_no AS "instalmentNo", cargo_ref AS "cargoRef", lien_flag AS "lienFlag", treaty_ref AS "treatyRef" FROM qnm.emea_cargo_instalment WHERE instalment_no = $1 ORDER BY cargo_ref LIMIT 500',
      [instalmentNo],
    );
    return rows;
  }

}

/** Emea cargo instalment reports on when the vessel changes flag. */
export function isEmeaCargoInstalmentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo instalment reverses for sanction screening. */
export function isEmeaCargoInstalmentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo instalment reverses before it reaches the ledger. */
export function isEmeaCargoInstalmentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo instalment approves for sanction screening. */
export function isEmeaCargoInstalmentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo instalment approves so finance can reconcile. */
export function isEmeaCargoInstalmentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo instalment reports on when the vessel changes flag. */
export function isEmeaCargoInstalmentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo instalment reconciles for sanction screening. */
export function isEmeaCargoInstalmentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

