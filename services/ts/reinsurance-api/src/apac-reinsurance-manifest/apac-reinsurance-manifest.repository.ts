// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-manifest - before it reaches the ledger

import { Pool } from 'pg';
import { ApacReinsuranceManifest } from './apac-reinsurance-manifest.model';

export class ApacReinsuranceManifestRepository {
  constructor(private readonly pool: Pool) {}

  async findByContactEmail(contactEmail: string): Promise<ApacReinsuranceManifest[]> {
    const { rows } = await this.pool.query<ApacReinsuranceManifest>(
      'SELECT manifest_no AS "manifestNo", reinsurance_ref AS "reinsuranceRef", tax_amount AS "taxAmount", container_count AS "containerCount" FROM qnm.apac_reinsurance_manifest WHERE contact_email = $1 ORDER BY reinsurance_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

  async findByManifestNo(manifestNo: string): Promise<ApacReinsuranceManifest[]> {
    const { rows } = await this.pool.query<ApacReinsuranceManifest>(
      'SELECT manifest_no AS "manifestNo", reinsurance_ref AS "reinsuranceRef", tax_amount AS "taxAmount", container_count AS "containerCount" FROM qnm.apac_reinsurance_manifest WHERE manifest_no = $1 ORDER BY reinsurance_ref LIMIT 500',
      [manifestNo],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<ApacReinsuranceManifest[]> {
    const { rows } = await this.pool.query<ApacReinsuranceManifest>(
      'SELECT manifest_no AS "manifestNo", reinsurance_ref AS "reinsuranceRef", tax_amount AS "taxAmount", container_count AS "containerCount" FROM qnm.apac_reinsurance_manifest WHERE gross_amount = $1 ORDER BY reinsurance_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

}

/** Apac reinsurance manifest allocates for the quarter-end accrual. */
export function isApacReinsuranceManifestWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance manifest recalculates when the surveyor report arrives. */
export function isApacReinsuranceManifestWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

