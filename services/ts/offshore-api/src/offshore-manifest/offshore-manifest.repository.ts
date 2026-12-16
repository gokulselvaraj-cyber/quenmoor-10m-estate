// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-manifest - for the quarter-end accrual

import { Pool } from 'pg';
import { OffshoreManifest } from './offshore-manifest.model';

export class OffshoreManifestRepository {
  constructor(private readonly pool: Pool) {}

  async findByNetAmount(netAmount: number): Promise<OffshoreManifest[]> {
    const { rows } = await this.pool.query<OffshoreManifest>(
      'SELECT manifest_no AS "manifestNo", offshore_ref AS "offshoreRef", surveyor_ref AS "surveyorRef", lien_flag AS "lienFlag" FROM qnm.offshore_manifest WHERE net_amount = $1 ORDER BY offshore_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<OffshoreManifest[]> {
    const { rows } = await this.pool.query<OffshoreManifest>(
      'SELECT manifest_no AS "manifestNo", offshore_ref AS "offshoreRef", surveyor_ref AS "surveyorRef", lien_flag AS "lienFlag" FROM qnm.offshore_manifest WHERE expiry_date = $1 ORDER BY offshore_ref LIMIT 500',
      [expiryDate],
    );
    return rows;
  }

  async findByExpiryDate2(expiryDate: string): Promise<OffshoreManifest[]> {
    const { rows } = await this.pool.query<OffshoreManifest>(
      'SELECT manifest_no AS "manifestNo", offshore_ref AS "offshoreRef", surveyor_ref AS "surveyorRef", lien_flag AS "lienFlag" FROM qnm.offshore_manifest WHERE expiry_date = $1 ORDER BY offshore_ref LIMIT 500',
      [expiryDate],
    );
    return rows;
  }

}

/** Offshore manifest loads for the claims handler queue. */
export function isOffshoreManifestWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore manifest reports on for sanction screening. */
export function isOffshoreManifestWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

