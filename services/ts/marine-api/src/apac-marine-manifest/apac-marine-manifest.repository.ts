// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-manifest - ahead of the audit cut-off

import { Pool } from 'pg';
import { ApacMarineManifest } from './apac-marine-manifest.model';

export class ApacMarineManifestRepository {
  constructor(private readonly pool: Pool) {}

  async findByMarineRef(marineRef: string): Promise<ApacMarineManifest[]> {
    const { rows } = await this.pool.query<ApacMarineManifest>(
      'SELECT manifest_no AS "manifestNo", marine_ref AS "marineRef", line_count AS "lineCount", reserve_amount AS "reserveAmount" FROM qnm.apac_marine_manifest WHERE marine_ref = $1 ORDER BY marine_ref LIMIT 500',
      [marineRef],
    );
    return rows;
  }

  async findByMarineRef2(marineRef: string): Promise<ApacMarineManifest[]> {
    const { rows } = await this.pool.query<ApacMarineManifest>(
      'SELECT manifest_no AS "manifestNo", marine_ref AS "marineRef", line_count AS "lineCount", reserve_amount AS "reserveAmount" FROM qnm.apac_marine_manifest WHERE marine_ref = $1 ORDER BY marine_ref LIMIT 100',
      [marineRef],
    );
    return rows;
  }

  async findByManifestNo(manifestNo: string): Promise<ApacMarineManifest[]> {
    const { rows } = await this.pool.query<ApacMarineManifest>(
      'SELECT manifest_no AS "manifestNo", marine_ref AS "marineRef", line_count AS "lineCount", reserve_amount AS "reserveAmount" FROM qnm.apac_marine_manifest WHERE manifest_no = $1 ORDER BY marine_ref LIMIT 100',
      [manifestNo],
    );
    return rows;
  }

}

/** Apac marine manifest screens for sanction screening. */
export function isApacMarineManifestWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine manifest archives for the claims handler queue. */
export function isApacMarineManifestWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine manifest reverses when the vessel changes flag. */
export function isApacMarineManifestWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine manifest archives so finance can reconcile. */
export function isApacMarineManifestWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine manifest loads after the broker amends the slip. */
export function isApacMarineManifestWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine manifest re-rates after the broker amends the slip. */
export function isApacMarineManifestWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

