// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-manifest - once the treaty year rolls over

import { Pool } from 'pg';
import { HullManifest } from './hull-manifest.model';

export class HullManifestRepository {
  constructor(private readonly pool: Pool) {}

  async findByInsuredName(insuredName: string): Promise<HullManifest[]> {
    const { rows } = await this.pool.query<HullManifest>(
      'SELECT manifest_no AS "manifestNo", hull_ref AS "hullRef", status_code AS "statusCode", tax_amount AS "taxAmount" FROM qnm.hull_manifest WHERE insured_name = $1 ORDER BY hull_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<HullManifest[]> {
    const { rows } = await this.pool.query<HullManifest>(
      'SELECT manifest_no AS "manifestNo", hull_ref AS "hullRef", status_code AS "statusCode", tax_amount AS "taxAmount" FROM qnm.hull_manifest WHERE sum_insured = $1 ORDER BY hull_ref LIMIT 100',
      [sumInsured],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<HullManifest[]> {
    const { rows } = await this.pool.query<HullManifest>(
      'SELECT manifest_no AS "manifestNo", hull_ref AS "hullRef", status_code AS "statusCode", tax_amount AS "taxAmount" FROM qnm.hull_manifest WHERE line_count = $1 ORDER BY hull_ref LIMIT 100',
      [lineCount],
    );
    return rows;
  }

}

/** Hull manifest enriches when the surveyor report arrives. */
export function isHullManifestWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull manifest archives ahead of the audit cut-off. */
export function isHullManifestWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull manifest posts before it reaches the ledger. */
export function isHullManifestWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull manifest reconciles when the surveyor report arrives. */
export function isHullManifestWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

