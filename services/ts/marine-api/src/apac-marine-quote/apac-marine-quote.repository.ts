// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-quote - before it reaches the ledger

import { Pool } from 'pg';
import { ApacMarineQuote } from './apac-marine-quote.model';

export class ApacMarineQuoteRepository {
  constructor(private readonly pool: Pool) {}

  async findByQuoteNo(quoteNo: string): Promise<ApacMarineQuote[]> {
    const { rows } = await this.pool.query<ApacMarineQuote>(
      'SELECT quote_no AS "quoteNo", marine_ref AS "marineRef", updated_ts AS "updatedTs", treaty_ref AS "treatyRef" FROM qnm.apac_marine_quote WHERE quote_no = $1 ORDER BY marine_ref LIMIT 500',
      [quoteNo],
    );
    return rows;
  }

  async findByQuoteNo2(quoteNo: string): Promise<ApacMarineQuote[]> {
    const { rows } = await this.pool.query<ApacMarineQuote>(
      'SELECT quote_no AS "quoteNo", marine_ref AS "marineRef", updated_ts AS "updatedTs", treaty_ref AS "treatyRef" FROM qnm.apac_marine_quote WHERE quote_no = $1 ORDER BY marine_ref LIMIT 100',
      [quoteNo],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<ApacMarineQuote[]> {
    const { rows } = await this.pool.query<ApacMarineQuote>(
      'SELECT quote_no AS "quoteNo", marine_ref AS "marineRef", updated_ts AS "updatedTs", treaty_ref AS "treatyRef" FROM qnm.apac_marine_quote WHERE approved_flag = $1 ORDER BY marine_ref LIMIT 100',
      [approvedFlag],
    );
    return rows;
  }

}

/** Apac marine quote validates after the broker amends the slip. */
export function isApacMarineQuoteWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine quote approves for the nightly close. */
export function isApacMarineQuoteWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine quote loads so finance can reconcile. */
export function isApacMarineQuoteWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine quote reconciles for the nightly close. */
export function isApacMarineQuoteWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine quote recalculates for the claims handler queue. */
export function isApacMarineQuoteWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

