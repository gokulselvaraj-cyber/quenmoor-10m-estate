// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-manifest - for the claims handler queue

import { Pool } from 'pg';
import { ApacTransitManifest } from './apac-transit-manifest.model';

export class ApacTransitManifestRepository {
  constructor(private readonly pool: Pool) {}

  async findByDeductibleAmount(deductibleAmount: number): Promise<ApacTransitManifest[]> {
    const { rows } = await this.pool.query<ApacTransitManifest>(
      'SELECT manifest_no AS "manifestNo", transit_ref AS "transitRef", deductible_amount AS "deductibleAmount", priority AS "priority" FROM qnm.apac_transit_manifest WHERE deductible_amount = $1 ORDER BY transit_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<ApacTransitManifest[]> {
    const { rows } = await this.pool.query<ApacTransitManifest>(
      'SELECT manifest_no AS "manifestNo", transit_ref AS "transitRef", deductible_amount AS "deductibleAmount", priority AS "priority" FROM qnm.apac_transit_manifest WHERE line_count = $1 ORDER BY transit_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

  async findByLineCount2(lineCount: number): Promise<ApacTransitManifest[]> {
    const { rows } = await this.pool.query<ApacTransitManifest>(
      'SELECT manifest_no AS "manifestNo", transit_ref AS "transitRef", deductible_amount AS "deductibleAmount", priority AS "priority" FROM qnm.apac_transit_manifest WHERE line_count = $1 ORDER BY transit_ref LIMIT 100',
      [lineCount],
    );
    return rows;
  }

}

/** Apac transit manifest flags when the vessel changes flag. */
export function isApacTransitManifestWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit manifest reconciles once the treaty year rolls over. */
export function isApacTransitManifestWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

