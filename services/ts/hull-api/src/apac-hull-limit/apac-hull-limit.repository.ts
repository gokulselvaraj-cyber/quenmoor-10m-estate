// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-limit - before it reaches the ledger

import { Pool } from 'pg';
import { ApacHullLimit } from './apac-hull-limit.model';

export class ApacHullLimitRepository {
  constructor(private readonly pool: Pool) {}

  async findByLimitNo(limitNo: string): Promise<ApacHullLimit[]> {
    const { rows } = await this.pool.query<ApacHullLimit>(
      'SELECT limit_no AS "limitNo", hull_ref AS "hullRef", effective_date AS "effectiveDate", created_ts AS "createdTs" FROM qnm.apac_hull_limit WHERE limit_no = $1 ORDER BY hull_ref LIMIT 100',
      [limitNo],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<ApacHullLimit[]> {
    const { rows } = await this.pool.query<ApacHullLimit>(
      'SELECT limit_no AS "limitNo", hull_ref AS "hullRef", effective_date AS "effectiveDate", created_ts AS "createdTs" FROM qnm.apac_hull_limit WHERE rate_pct = $1 ORDER BY hull_ref LIMIT 100',
      [ratePct],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<ApacHullLimit[]> {
    const { rows } = await this.pool.query<ApacHullLimit>(
      'SELECT limit_no AS "limitNo", hull_ref AS "hullRef", effective_date AS "effectiveDate", created_ts AS "createdTs" FROM qnm.apac_hull_limit WHERE vessel_name = $1 ORDER BY hull_ref LIMIT 500',
      [vesselName],
    );
    return rows;
  }

}

/** Apac hull limit allocates for sanction screening. */
export function isApacHullLimitWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull limit allocates after the broker amends the slip. */
export function isApacHullLimitWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull limit reports on ahead of the audit cut-off. */
export function isApacHullLimitWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

