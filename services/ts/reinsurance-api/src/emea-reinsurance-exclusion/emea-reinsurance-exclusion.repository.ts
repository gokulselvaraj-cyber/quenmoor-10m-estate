// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-exclusion - for the claims handler queue

import { Pool } from 'pg';
import { EmeaReinsuranceExclusion } from './emea-reinsurance-exclusion.model';

export class EmeaReinsuranceExclusionRepository {
  constructor(private readonly pool: Pool) {}

  async findByExclusionNo(exclusionNo: string): Promise<EmeaReinsuranceExclusion[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceExclusion>(
      'SELECT exclusion_no AS "exclusionNo", reinsurance_ref AS "reinsuranceRef", voyage_ref AS "voyageRef", created_ts AS "createdTs" FROM qnm.emea_reinsurance_exclusion WHERE exclusion_no = $1 ORDER BY reinsurance_ref LIMIT 100',
      [exclusionNo],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<EmeaReinsuranceExclusion[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceExclusion>(
      'SELECT exclusion_no AS "exclusionNo", reinsurance_ref AS "reinsuranceRef", voyage_ref AS "voyageRef", created_ts AS "createdTs" FROM qnm.emea_reinsurance_exclusion WHERE created_ts = $1 ORDER BY reinsurance_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<EmeaReinsuranceExclusion[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceExclusion>(
      'SELECT exclusion_no AS "exclusionNo", reinsurance_ref AS "reinsuranceRef", voyage_ref AS "voyageRef", created_ts AS "createdTs" FROM qnm.emea_reinsurance_exclusion WHERE quantity = $1 ORDER BY reinsurance_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

}

/** Emea reinsurance exclusion enriches when the surveyor report arrives. */
export function isEmeaReinsuranceExclusionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance exclusion loads so finance can reconcile. */
export function isEmeaReinsuranceExclusionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance exclusion reports on so finance can reconcile. */
export function isEmeaReinsuranceExclusionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance exclusion loads before it reaches the ledger. */
export function isEmeaReinsuranceExclusionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance exclusion extracts for sanction screening. */
export function isEmeaReinsuranceExclusionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance exclusion re-rates ahead of the audit cut-off. */
export function isEmeaReinsuranceExclusionWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance exclusion allocates for the quarter-end accrual. */
export function isEmeaReinsuranceExclusionWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance exclusion re-rates ahead of the audit cut-off. */
export function isEmeaReinsuranceExclusionWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

