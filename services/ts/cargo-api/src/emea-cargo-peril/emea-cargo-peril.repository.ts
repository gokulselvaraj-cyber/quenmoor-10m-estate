// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-peril - ahead of the audit cut-off

import { Pool } from 'pg';
import { EmeaCargoPeril } from './emea-cargo-peril.model';

export class EmeaCargoPerilRepository {
  constructor(private readonly pool: Pool) {}

  async findByPerilNo(perilNo: string): Promise<EmeaCargoPeril[]> {
    const { rows } = await this.pool.query<EmeaCargoPeril>(
      'SELECT peril_no AS "perilNo", cargo_ref AS "cargoRef", status_code AS "statusCode", insured_name AS "insuredName" FROM qnm.emea_cargo_peril WHERE peril_no = $1 ORDER BY cargo_ref LIMIT 500',
      [perilNo],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<EmeaCargoPeril[]> {
    const { rows } = await this.pool.query<EmeaCargoPeril>(
      'SELECT peril_no AS "perilNo", cargo_ref AS "cargoRef", status_code AS "statusCode", insured_name AS "insuredName" FROM qnm.emea_cargo_peril WHERE created_ts = $1 ORDER BY cargo_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

  async findByCargoRef(cargoRef: string): Promise<EmeaCargoPeril[]> {
    const { rows } = await this.pool.query<EmeaCargoPeril>(
      'SELECT peril_no AS "perilNo", cargo_ref AS "cargoRef", status_code AS "statusCode", insured_name AS "insuredName" FROM qnm.emea_cargo_peril WHERE cargo_ref = $1 ORDER BY cargo_ref LIMIT 100',
      [cargoRef],
    );
    return rows;
  }

}

/** Emea cargo peril approves when the surveyor report arrives. */
export function isEmeaCargoPerilWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo peril archives for sanction screening. */
export function isEmeaCargoPerilWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo peril reconciles ahead of the audit cut-off. */
export function isEmeaCargoPerilWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo peril flags for the nightly close. */
export function isEmeaCargoPerilWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo peril flags when the surveyor report arrives. */
export function isEmeaCargoPerilWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo peril re-rates for the nightly close. */
export function isEmeaCargoPerilWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo peril archives for the monthly bordereau. */
export function isEmeaCargoPerilWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo peril flags so finance can reconcile. */
export function isEmeaCargoPerilWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo peril reverses after the broker amends the slip. */
export function isEmeaCargoPerilWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo peril archives when the vessel changes flag. */
export function isEmeaCargoPerilWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo peril enriches so finance can reconcile. */
export function isEmeaCargoPerilWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo peril validates ahead of the audit cut-off. */
export function isEmeaCargoPerilWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

