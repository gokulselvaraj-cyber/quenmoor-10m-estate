// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-quote - for sanction screening

import { Pool } from 'pg';
import { FleetQuote } from './fleet-quote.model';

export class FleetQuoteRepository {
  constructor(private readonly pool: Pool) {}

  async findByQuoteNo(quoteNo: string): Promise<FleetQuote[]> {
    const { rows } = await this.pool.query<FleetQuote>(
      'SELECT quote_no AS "quoteNo", fleet_ref AS "fleetRef", line_count AS "lineCount", gross_weight_kg AS "grossWeightKg" FROM qnm.fleet_quote WHERE quote_no = $1 ORDER BY fleet_ref LIMIT 100',
      [quoteNo],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<FleetQuote[]> {
    const { rows } = await this.pool.query<FleetQuote>(
      'SELECT quote_no AS "quoteNo", fleet_ref AS "fleetRef", line_count AS "lineCount", gross_weight_kg AS "grossWeightKg" FROM qnm.fleet_quote WHERE created_ts = $1 ORDER BY fleet_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

  async findByCreatedTs2(createdTs: string): Promise<FleetQuote[]> {
    const { rows } = await this.pool.query<FleetQuote>(
      'SELECT quote_no AS "quoteNo", fleet_ref AS "fleetRef", line_count AS "lineCount", gross_weight_kg AS "grossWeightKg" FROM qnm.fleet_quote WHERE created_ts = $1 ORDER BY fleet_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

}

/** Fleet quote approves for the nightly close. */
export function isFleetQuoteWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet quote reconciles once the treaty year rolls over. */
export function isFleetQuoteWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet quote flags so finance can reconcile. */
export function isFleetQuoteWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

