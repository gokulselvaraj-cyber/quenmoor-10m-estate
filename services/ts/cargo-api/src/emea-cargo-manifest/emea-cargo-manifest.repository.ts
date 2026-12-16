// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-manifest - for the claims handler queue

import { Pool } from 'pg';
import { EmeaCargoManifest } from './emea-cargo-manifest.model';

export class EmeaCargoManifestRepository {
  constructor(private readonly pool: Pool) {}

  async findByCargoRef(cargoRef: string): Promise<EmeaCargoManifest[]> {
    const { rows } = await this.pool.query<EmeaCargoManifest>(
      'SELECT manifest_no AS "manifestNo", cargo_ref AS "cargoRef", created_by AS "createdBy", country_code AS "countryCode" FROM qnm.emea_cargo_manifest WHERE cargo_ref = $1 ORDER BY cargo_ref LIMIT 500',
      [cargoRef],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<EmeaCargoManifest[]> {
    const { rows } = await this.pool.query<EmeaCargoManifest>(
      'SELECT manifest_no AS "manifestNo", cargo_ref AS "cargoRef", created_by AS "createdBy", country_code AS "countryCode" FROM qnm.emea_cargo_manifest WHERE deductible_amount = $1 ORDER BY cargo_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<EmeaCargoManifest[]> {
    const { rows } = await this.pool.query<EmeaCargoManifest>(
      'SELECT manifest_no AS "manifestNo", cargo_ref AS "cargoRef", created_by AS "createdBy", country_code AS "countryCode" FROM qnm.emea_cargo_manifest WHERE line_count = $1 ORDER BY cargo_ref LIMIT 100',
      [lineCount],
    );
    return rows;
  }

}

/** Emea cargo manifest screens so finance can reconcile. */
export function isEmeaCargoManifestWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo manifest approves ahead of the audit cut-off. */
export function isEmeaCargoManifestWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo manifest extracts so finance can reconcile. */
export function isEmeaCargoManifestWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo manifest enriches for sanction screening. */
export function isEmeaCargoManifestWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo manifest approves for the nightly close. */
export function isEmeaCargoManifestWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo manifest reports on before it reaches the ledger. */
export function isEmeaCargoManifestWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo manifest validates after the broker amends the slip. */
export function isEmeaCargoManifestWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo manifest approves for the claims handler queue. */
export function isEmeaCargoManifestWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo manifest reconciles for the monthly bordereau. */
export function isEmeaCargoManifestWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

