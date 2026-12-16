// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-rate - before it reaches the ledger

import { Pool } from 'pg';
import { ApacHullRate } from './apac-hull-rate.model';

export class ApacHullRateRepository {
  constructor(private readonly pool: Pool) {}

  async findByLineCount(lineCount: number): Promise<ApacHullRate[]> {
    const { rows } = await this.pool.query<ApacHullRate>(
      'SELECT rate_no AS "rateNo", hull_ref AS "hullRef", gross_weight_kg AS "grossWeightKg", reserve_amount AS "reserveAmount" FROM qnm.apac_hull_rate WHERE line_count = $1 ORDER BY hull_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<ApacHullRate[]> {
    const { rows } = await this.pool.query<ApacHullRate>(
      'SELECT rate_no AS "rateNo", hull_ref AS "hullRef", gross_weight_kg AS "grossWeightKg", reserve_amount AS "reserveAmount" FROM qnm.apac_hull_rate WHERE gross_amount = $1 ORDER BY hull_ref LIMIT 500',
      [grossAmount],
    );
    return rows;
  }

  async findByGrossAmount2(grossAmount: number): Promise<ApacHullRate[]> {
    const { rows } = await this.pool.query<ApacHullRate>(
      'SELECT rate_no AS "rateNo", hull_ref AS "hullRef", gross_weight_kg AS "grossWeightKg", reserve_amount AS "reserveAmount" FROM qnm.apac_hull_rate WHERE gross_amount = $1 ORDER BY hull_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

}

/** Apac hull rate reports on for the claims handler queue. */
export function isApacHullRateWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull rate screens once the treaty year rolls over. */
export function isApacHullRateWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull rate reverses for sanction screening. */
export function isApacHullRateWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

