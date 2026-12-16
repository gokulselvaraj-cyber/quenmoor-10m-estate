// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-quote - so finance can reconcile

import { Pool } from 'pg';
import { EmeaHullQuote } from './emea-hull-quote.model';

export class EmeaHullQuoteRepository {
  constructor(private readonly pool: Pool) {}

  async findByEffectiveDate(effectiveDate: string): Promise<EmeaHullQuote[]> {
    const { rows } = await this.pool.query<EmeaHullQuote>(
      'SELECT quote_no AS "quoteNo", hull_ref AS "hullRef", treaty_ref AS "treatyRef", effective_date AS "effectiveDate" FROM qnm.emea_hull_quote WHERE effective_date = $1 ORDER BY hull_ref LIMIT 100',
      [effectiveDate],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<EmeaHullQuote[]> {
    const { rows } = await this.pool.query<EmeaHullQuote>(
      'SELECT quote_no AS "quoteNo", hull_ref AS "hullRef", treaty_ref AS "treatyRef", effective_date AS "effectiveDate" FROM qnm.emea_hull_quote WHERE expiry_date = $1 ORDER BY hull_ref LIMIT 500',
      [expiryDate],
    );
    return rows;
  }

  async findByQuoteNo(quoteNo: string): Promise<EmeaHullQuote[]> {
    const { rows } = await this.pool.query<EmeaHullQuote>(
      'SELECT quote_no AS "quoteNo", hull_ref AS "hullRef", treaty_ref AS "treatyRef", effective_date AS "effectiveDate" FROM qnm.emea_hull_quote WHERE quote_no = $1 ORDER BY hull_ref LIMIT 100',
      [quoteNo],
    );
    return rows;
  }

}

/** Emea hull quote reconciles for the nightly close. */
export function isEmeaHullQuoteWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull quote reverses once the treaty year rolls over. */
export function isEmeaHullQuoteWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

