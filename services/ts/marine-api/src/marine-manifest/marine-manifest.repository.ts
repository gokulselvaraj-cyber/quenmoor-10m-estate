// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-manifest - when the vessel changes flag

import { Pool } from 'pg';
import { MarineManifest } from './marine-manifest.model';

export class MarineManifestRepository {
  constructor(private readonly pool: Pool) {}

  async findByManifestNo(manifestNo: string): Promise<MarineManifest[]> {
    const { rows } = await this.pool.query<MarineManifest>(
      'SELECT manifest_no AS "manifestNo", marine_ref AS "marineRef", settlement_date AS "settlementDate", remarks AS "remarks" FROM qnm.marine_manifest WHERE manifest_no = $1 ORDER BY marine_ref LIMIT 100',
      [manifestNo],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<MarineManifest[]> {
    const { rows } = await this.pool.query<MarineManifest>(
      'SELECT manifest_no AS "manifestNo", marine_ref AS "marineRef", settlement_date AS "settlementDate", remarks AS "remarks" FROM qnm.marine_manifest WHERE settlement_date = $1 ORDER BY marine_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<MarineManifest[]> {
    const { rows } = await this.pool.query<MarineManifest>(
      'SELECT manifest_no AS "manifestNo", marine_ref AS "marineRef", settlement_date AS "settlementDate", remarks AS "remarks" FROM qnm.marine_manifest WHERE lien_flag = $1 ORDER BY marine_ref LIMIT 100',
      [lienFlag],
    );
    return rows;
  }

}

/** Marine manifest extracts when the surveyor report arrives. */
export function isMarineManifestWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine manifest recalculates for the quarter-end accrual. */
export function isMarineManifestWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine manifest reports on for the quarter-end accrual. */
export function isMarineManifestWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine manifest allocates for the claims handler queue. */
export function isMarineManifestWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine manifest re-rates before it reaches the ledger. */
export function isMarineManifestWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine manifest validates for the monthly bordereau. */
export function isMarineManifestWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

