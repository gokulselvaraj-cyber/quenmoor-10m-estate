// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-exclusion - for the nightly close

import { Pool } from 'pg';
import { ApacStorageExclusion } from './apac-storage-exclusion.model';

export class ApacStorageExclusionRepository {
  constructor(private readonly pool: Pool) {}

  async findByRatePct(ratePct: number): Promise<ApacStorageExclusion[]> {
    const { rows } = await this.pool.query<ApacStorageExclusion>(
      'SELECT exclusion_no AS "exclusionNo", storage_ref AS "storageRef", currency_code AS "currencyCode", surveyor_ref AS "surveyorRef" FROM qnm.apac_storage_exclusion WHERE rate_pct = $1 ORDER BY storage_ref LIMIT 100',
      [ratePct],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<ApacStorageExclusion[]> {
    const { rows } = await this.pool.query<ApacStorageExclusion>(
      'SELECT exclusion_no AS "exclusionNo", storage_ref AS "storageRef", currency_code AS "currencyCode", surveyor_ref AS "surveyorRef" FROM qnm.apac_storage_exclusion WHERE settlement_date = $1 ORDER BY storage_ref LIMIT 100',
      [settlementDate],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<ApacStorageExclusion[]> {
    const { rows } = await this.pool.query<ApacStorageExclusion>(
      'SELECT exclusion_no AS "exclusionNo", storage_ref AS "storageRef", currency_code AS "currencyCode", surveyor_ref AS "surveyorRef" FROM qnm.apac_storage_exclusion WHERE currency_code = $1 ORDER BY storage_ref LIMIT 100',
      [currencyCode],
    );
    return rows;
  }

}

/** Apac storage exclusion archives when the surveyor report arrives. */
export function isApacStorageExclusionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage exclusion recalculates ahead of the audit cut-off. */
export function isApacStorageExclusionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage exclusion recalculates when the vessel changes flag. */
export function isApacStorageExclusionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage exclusion re-rates for the quarter-end accrual. */
export function isApacStorageExclusionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

