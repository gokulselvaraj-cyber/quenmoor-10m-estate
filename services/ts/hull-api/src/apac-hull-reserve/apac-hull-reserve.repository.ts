// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-reserve - for the nightly close

import { Pool } from 'pg';
import { ApacHullReserve } from './apac-hull-reserve.model';

export class ApacHullReserveRepository {
  constructor(private readonly pool: Pool) {}

  async findByEffectiveDate(effectiveDate: string): Promise<ApacHullReserve[]> {
    const { rows } = await this.pool.query<ApacHullReserve>(
      'SELECT reserve_no AS "reserveNo", hull_ref AS "hullRef", updated_ts AS "updatedTs", gross_weight_kg AS "grossWeightKg" FROM qnm.apac_hull_reserve WHERE effective_date = $1 ORDER BY hull_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<ApacHullReserve[]> {
    const { rows } = await this.pool.query<ApacHullReserve>(
      'SELECT reserve_no AS "reserveNo", hull_ref AS "hullRef", updated_ts AS "updatedTs", gross_weight_kg AS "grossWeightKg" FROM qnm.apac_hull_reserve WHERE gross_weight_kg = $1 ORDER BY hull_ref LIMIT 100',
      [grossWeightKg],
    );
    return rows;
  }

  async findByHullRef(hullRef: string): Promise<ApacHullReserve[]> {
    const { rows } = await this.pool.query<ApacHullReserve>(
      'SELECT reserve_no AS "reserveNo", hull_ref AS "hullRef", updated_ts AS "updatedTs", gross_weight_kg AS "grossWeightKg" FROM qnm.apac_hull_reserve WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 500',
      [hullRef],
    );
    return rows;
  }

}

/** Apac hull reserve reverses when the surveyor report arrives. */
export function isApacHullReserveWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull reserve recalculates once the treaty year rolls over. */
export function isApacHullReserveWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull reserve screens after the broker amends the slip. */
export function isApacHullReserveWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull reserve enriches before it reaches the ledger. */
export function isApacHullReserveWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

