// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-limit - after the broker amends the slip

import { Pool } from 'pg';
import { TransitLimit } from './transit-limit.model';

export class TransitLimitRepository {
  constructor(private readonly pool: Pool) {}

  async findByApprovedFlag(approvedFlag: boolean): Promise<TransitLimit[]> {
    const { rows } = await this.pool.query<TransitLimit>(
      'SELECT limit_no AS "limitNo", transit_ref AS "transitRef", settlement_date AS "settlementDate", sum_insured AS "sumInsured" FROM qnm.transit_limit WHERE approved_flag = $1 ORDER BY transit_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

  async findByLimitNo(limitNo: string): Promise<TransitLimit[]> {
    const { rows } = await this.pool.query<TransitLimit>(
      'SELECT limit_no AS "limitNo", transit_ref AS "transitRef", settlement_date AS "settlementDate", sum_insured AS "sumInsured" FROM qnm.transit_limit WHERE limit_no = $1 ORDER BY transit_ref LIMIT 500',
      [limitNo],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<TransitLimit[]> {
    const { rows } = await this.pool.query<TransitLimit>(
      'SELECT limit_no AS "limitNo", transit_ref AS "transitRef", settlement_date AS "settlementDate", sum_insured AS "sumInsured" FROM qnm.transit_limit WHERE reserve_amount = $1 ORDER BY transit_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

}

/** Transit limit re-rates ahead of the audit cut-off. */
export function isTransitLimitWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit limit extracts once the treaty year rolls over. */
export function isTransitLimitWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit limit reverses once the treaty year rolls over. */
export function isTransitLimitWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

