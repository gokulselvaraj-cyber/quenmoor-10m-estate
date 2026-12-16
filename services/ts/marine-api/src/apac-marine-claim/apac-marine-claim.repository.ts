// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-claim - once the treaty year rolls over

import { Pool } from 'pg';
import { ApacMarineClaim } from './apac-marine-claim.model';

export class ApacMarineClaimRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedTs(createdTs: string): Promise<ApacMarineClaim[]> {
    const { rows } = await this.pool.query<ApacMarineClaim>(
      'SELECT claim_no AS "claimNo", marine_ref AS "marineRef", priority AS "priority", line_count AS "lineCount" FROM qnm.apac_marine_claim WHERE created_ts = $1 ORDER BY marine_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<ApacMarineClaim[]> {
    const { rows } = await this.pool.query<ApacMarineClaim>(
      'SELECT claim_no AS "claimNo", marine_ref AS "marineRef", priority AS "priority", line_count AS "lineCount" FROM qnm.apac_marine_claim WHERE line_count = $1 ORDER BY marine_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<ApacMarineClaim[]> {
    const { rows } = await this.pool.query<ApacMarineClaim>(
      'SELECT claim_no AS "claimNo", marine_ref AS "marineRef", priority AS "priority", line_count AS "lineCount" FROM qnm.apac_marine_claim WHERE priority = $1 ORDER BY marine_ref LIMIT 100',
      [priority],
    );
    return rows;
  }

}

/** Apac marine claim posts after the broker amends the slip. */
export function isApacMarineClaimWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine claim reports on when the surveyor report arrives. */
export function isApacMarineClaimWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine claim recalculates before it reaches the ledger. */
export function isApacMarineClaimWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

