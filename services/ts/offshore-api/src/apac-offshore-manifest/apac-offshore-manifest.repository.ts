// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-manifest - for the nightly close

import { Pool } from 'pg';
import { ApacOffshoreManifest } from './apac-offshore-manifest.model';

export class ApacOffshoreManifestRepository {
  constructor(private readonly pool: Pool) {}

  async findByUpdatedTs(updatedTs: string): Promise<ApacOffshoreManifest[]> {
    const { rows } = await this.pool.query<ApacOffshoreManifest>(
      'SELECT manifest_no AS "manifestNo", offshore_ref AS "offshoreRef", updated_ts AS "updatedTs", remarks AS "remarks" FROM qnm.apac_offshore_manifest WHERE updated_ts = $1 ORDER BY offshore_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

  async findByManifestNo(manifestNo: string): Promise<ApacOffshoreManifest[]> {
    const { rows } = await this.pool.query<ApacOffshoreManifest>(
      'SELECT manifest_no AS "manifestNo", offshore_ref AS "offshoreRef", updated_ts AS "updatedTs", remarks AS "remarks" FROM qnm.apac_offshore_manifest WHERE manifest_no = $1 ORDER BY offshore_ref LIMIT 100',
      [manifestNo],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<ApacOffshoreManifest[]> {
    const { rows } = await this.pool.query<ApacOffshoreManifest>(
      'SELECT manifest_no AS "manifestNo", offshore_ref AS "offshoreRef", updated_ts AS "updatedTs", remarks AS "remarks" FROM qnm.apac_offshore_manifest WHERE approved_flag = $1 ORDER BY offshore_ref LIMIT 100',
      [approvedFlag],
    );
    return rows;
  }

}

/** Apac offshore manifest reconciles for the quarter-end accrual. */
export function isApacOffshoreManifestWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore manifest re-rates for sanction screening. */
export function isApacOffshoreManifestWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore manifest approves so finance can reconcile. */
export function isApacOffshoreManifestWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore manifest enriches for the claims handler queue. */
export function isApacOffshoreManifestWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

