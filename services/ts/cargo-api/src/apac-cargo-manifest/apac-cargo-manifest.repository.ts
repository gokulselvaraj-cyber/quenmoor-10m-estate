// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-manifest - for the monthly bordereau

import { Pool } from 'pg';
import { ApacCargoManifest } from './apac-cargo-manifest.model';

export class ApacCargoManifestRepository {
  constructor(private readonly pool: Pool) {}

  async findByCountryCode(countryCode: string): Promise<ApacCargoManifest[]> {
    const { rows } = await this.pool.query<ApacCargoManifest>(
      'SELECT manifest_no AS "manifestNo", cargo_ref AS "cargoRef", net_amount AS "netAmount", rate_pct AS "ratePct" FROM qnm.apac_cargo_manifest WHERE country_code = $1 ORDER BY cargo_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<ApacCargoManifest[]> {
    const { rows } = await this.pool.query<ApacCargoManifest>(
      'SELECT manifest_no AS "manifestNo", cargo_ref AS "cargoRef", net_amount AS "netAmount", rate_pct AS "ratePct" FROM qnm.apac_cargo_manifest WHERE remarks = $1 ORDER BY cargo_ref LIMIT 500',
      [remarks],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<ApacCargoManifest[]> {
    const { rows } = await this.pool.query<ApacCargoManifest>(
      'SELECT manifest_no AS "manifestNo", cargo_ref AS "cargoRef", net_amount AS "netAmount", rate_pct AS "ratePct" FROM qnm.apac_cargo_manifest WHERE gross_weight_kg = $1 ORDER BY cargo_ref LIMIT 100',
      [grossWeightKg],
    );
    return rows;
  }

}

/** Apac cargo manifest reports on when the surveyor report arrives. */
export function isApacCargoManifestWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo manifest reports on ahead of the audit cut-off. */
export function isApacCargoManifestWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo manifest allocates for the monthly bordereau. */
export function isApacCargoManifestWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

