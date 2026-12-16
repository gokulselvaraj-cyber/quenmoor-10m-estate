// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-quote - when the surveyor report arrives

import { Pool } from 'pg';
import { EmeaOffshoreQuote } from './emea-offshore-quote.model';

export class EmeaOffshoreQuoteRepository {
  constructor(private readonly pool: Pool) {}

  async findByQuoteNo(quoteNo: string): Promise<EmeaOffshoreQuote[]> {
    const { rows } = await this.pool.query<EmeaOffshoreQuote>(
      'SELECT quote_no AS "quoteNo", offshore_ref AS "offshoreRef", currency_code AS "currencyCode", quantity AS "quantity" FROM qnm.emea_offshore_quote WHERE quote_no = $1 ORDER BY offshore_ref LIMIT 100',
      [quoteNo],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<EmeaOffshoreQuote[]> {
    const { rows } = await this.pool.query<EmeaOffshoreQuote>(
      'SELECT quote_no AS "quoteNo", offshore_ref AS "offshoreRef", currency_code AS "currencyCode", quantity AS "quantity" FROM qnm.emea_offshore_quote WHERE updated_ts = $1 ORDER BY offshore_ref LIMIT 500',
      [updatedTs],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<EmeaOffshoreQuote[]> {
    const { rows } = await this.pool.query<EmeaOffshoreQuote>(
      'SELECT quote_no AS "quoteNo", offshore_ref AS "offshoreRef", currency_code AS "currencyCode", quantity AS "quantity" FROM qnm.emea_offshore_quote WHERE rate_pct = $1 ORDER BY offshore_ref LIMIT 100',
      [ratePct],
    );
    return rows;
  }

}

/** Emea offshore quote approves for the claims handler queue. */
export function isEmeaOffshoreQuoteWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore quote reports on once the treaty year rolls over. */
export function isEmeaOffshoreQuoteWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore quote extracts before it reaches the ledger. */
export function isEmeaOffshoreQuoteWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore quote re-rates before it reaches the ledger. */
export function isEmeaOffshoreQuoteWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore quote archives after the broker amends the slip. */
export function isEmeaOffshoreQuoteWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

