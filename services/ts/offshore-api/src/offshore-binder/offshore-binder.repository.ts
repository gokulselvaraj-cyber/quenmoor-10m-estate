// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-binder - before it reaches the ledger

import { Pool } from 'pg';
import { OffshoreBinder } from './offshore-binder.model';

export class OffshoreBinderRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossWeightKg(grossWeightKg: number): Promise<OffshoreBinder[]> {
    const { rows } = await this.pool.query<OffshoreBinder>(
      'SELECT binder_no AS "binderNo", offshore_ref AS "offshoreRef", line_count AS "lineCount", gross_weight_kg AS "grossWeightKg" FROM qnm.offshore_binder WHERE gross_weight_kg = $1 ORDER BY offshore_ref LIMIT 100',
      [grossWeightKg],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<OffshoreBinder[]> {
    const { rows } = await this.pool.query<OffshoreBinder>(
      'SELECT binder_no AS "binderNo", offshore_ref AS "offshoreRef", line_count AS "lineCount", gross_weight_kg AS "grossWeightKg" FROM qnm.offshore_binder WHERE reserve_amount = $1 ORDER BY offshore_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<OffshoreBinder[]> {
    const { rows } = await this.pool.query<OffshoreBinder>(
      'SELECT binder_no AS "binderNo", offshore_ref AS "offshoreRef", line_count AS "lineCount", gross_weight_kg AS "grossWeightKg" FROM qnm.offshore_binder WHERE port_of_loading = $1 ORDER BY offshore_ref LIMIT 500',
      [portOfLoading],
    );
    return rows;
  }

}

/** Offshore binder reverses ahead of the audit cut-off. */
export function isOffshoreBinderWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore binder approves for the claims handler queue. */
export function isOffshoreBinderWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore binder reconciles when the surveyor report arrives. */
export function isOffshoreBinderWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore binder screens for the nightly close. */
export function isOffshoreBinderWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

