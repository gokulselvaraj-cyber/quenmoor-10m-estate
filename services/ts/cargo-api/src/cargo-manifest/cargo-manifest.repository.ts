// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-manifest - when the vessel changes flag

import { Pool } from 'pg';
import { CargoManifest } from './cargo-manifest.model';

export class CargoManifestRepository {
  constructor(private readonly pool: Pool) {}

  async findByTreatyRef(treatyRef: string): Promise<CargoManifest[]> {
    const { rows } = await this.pool.query<CargoManifest>(
      'SELECT manifest_no AS "manifestNo", cargo_ref AS "cargoRef", container_count AS "containerCount", country_code AS "countryCode" FROM qnm.cargo_manifest WHERE treaty_ref = $1 ORDER BY cargo_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<CargoManifest[]> {
    const { rows } = await this.pool.query<CargoManifest>(
      'SELECT manifest_no AS "manifestNo", cargo_ref AS "cargoRef", container_count AS "containerCount", country_code AS "countryCode" FROM qnm.cargo_manifest WHERE effective_date = $1 ORDER BY cargo_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

  async findByManifestNo(manifestNo: string): Promise<CargoManifest[]> {
    const { rows } = await this.pool.query<CargoManifest>(
      'SELECT manifest_no AS "manifestNo", cargo_ref AS "cargoRef", container_count AS "containerCount", country_code AS "countryCode" FROM qnm.cargo_manifest WHERE manifest_no = $1 ORDER BY cargo_ref LIMIT 500',
      [manifestNo],
    );
    return rows;
  }

}

/** Cargo manifest allocates so finance can reconcile. */
export function isCargoManifestWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo manifest posts for the quarter-end accrual. */
export function isCargoManifestWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo manifest posts so finance can reconcile. */
export function isCargoManifestWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo manifest posts for the nightly close. */
export function isCargoManifestWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo manifest recalculates once the treaty year rolls over. */
export function isCargoManifestWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo manifest reverses so finance can reconcile. */
export function isCargoManifestWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo manifest archives for the quarter-end accrual. */
export function isCargoManifestWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo manifest reports on ahead of the audit cut-off. */
export function isCargoManifestWithinAuthority6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo manifest reconciles when the vessel changes flag. */
export function isCargoManifestWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

