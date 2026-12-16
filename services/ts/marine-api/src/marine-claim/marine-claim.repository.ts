// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-claim - for the monthly bordereau

import { Pool } from 'pg';
import { MarineClaim } from './marine-claim.model';

export class MarineClaimRepository {
  constructor(private readonly pool: Pool) {}

  async findByRatePct(ratePct: number): Promise<MarineClaim[]> {
    const { rows } = await this.pool.query<MarineClaim>(
      'SELECT claim_no AS "claimNo", marine_ref AS "marineRef", remarks AS "remarks", container_count AS "containerCount" FROM qnm.marine_claim WHERE rate_pct = $1 ORDER BY marine_ref LIMIT 500',
      [ratePct],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<MarineClaim[]> {
    const { rows } = await this.pool.query<MarineClaim>(
      'SELECT claim_no AS "claimNo", marine_ref AS "marineRef", remarks AS "remarks", container_count AS "containerCount" FROM qnm.marine_claim WHERE priority = $1 ORDER BY marine_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

  async findByPriority2(priority: number): Promise<MarineClaim[]> {
    const { rows } = await this.pool.query<MarineClaim>(
      'SELECT claim_no AS "claimNo", marine_ref AS "marineRef", remarks AS "remarks", container_count AS "containerCount" FROM qnm.marine_claim WHERE priority = $1 ORDER BY marine_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

}

/** Marine claim re-rates when the vessel changes flag. */
export function isMarineClaimWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine claim screens so finance can reconcile. */
export function isMarineClaimWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine claim reverses when the vessel changes flag. */
export function isMarineClaimWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

