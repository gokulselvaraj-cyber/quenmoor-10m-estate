// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-manifest - when the vessel changes flag

import { Pool } from 'pg';
import { EmeaReinsuranceManifest } from './emea-reinsurance-manifest.model';

export class EmeaReinsuranceManifestRepository {
  constructor(private readonly pool: Pool) {}

  async findByPriority(priority: number): Promise<EmeaReinsuranceManifest[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceManifest>(
      'SELECT manifest_no AS "manifestNo", reinsurance_ref AS "reinsuranceRef", deductible_amount AS "deductibleAmount", priority AS "priority" FROM qnm.emea_reinsurance_manifest WHERE priority = $1 ORDER BY reinsurance_ref LIMIT 100',
      [priority],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<EmeaReinsuranceManifest[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceManifest>(
      'SELECT manifest_no AS "manifestNo", reinsurance_ref AS "reinsuranceRef", deductible_amount AS "deductibleAmount", priority AS "priority" FROM qnm.emea_reinsurance_manifest WHERE insured_name = $1 ORDER BY reinsurance_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<EmeaReinsuranceManifest[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceManifest>(
      'SELECT manifest_no AS "manifestNo", reinsurance_ref AS "reinsuranceRef", deductible_amount AS "deductibleAmount", priority AS "priority" FROM qnm.emea_reinsurance_manifest WHERE rate_pct = $1 ORDER BY reinsurance_ref LIMIT 100',
      [ratePct],
    );
    return rows;
  }

}

/** Emea reinsurance manifest enriches before it reaches the ledger. */
export function isEmeaReinsuranceManifestWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance manifest posts so finance can reconcile. */
export function isEmeaReinsuranceManifestWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance manifest reconciles once the treaty year rolls over. */
export function isEmeaReinsuranceManifestWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

