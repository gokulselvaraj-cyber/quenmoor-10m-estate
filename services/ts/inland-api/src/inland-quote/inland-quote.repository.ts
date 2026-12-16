// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-quote - once the treaty year rolls over

import { Pool } from 'pg';
import { InlandQuote } from './inland-quote.model';

export class InlandQuoteRepository {
  constructor(private readonly pool: Pool) {}

  async findByDeductibleAmount(deductibleAmount: number): Promise<InlandQuote[]> {
    const { rows } = await this.pool.query<InlandQuote>(
      'SELECT quote_no AS "quoteNo", inland_ref AS "inlandRef", deductible_amount AS "deductibleAmount", rate_pct AS "ratePct" FROM qnm.inland_quote WHERE deductible_amount = $1 ORDER BY inland_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

  async findByDeductibleAmount2(deductibleAmount: number): Promise<InlandQuote[]> {
    const { rows } = await this.pool.query<InlandQuote>(
      'SELECT quote_no AS "quoteNo", inland_ref AS "inlandRef", deductible_amount AS "deductibleAmount", rate_pct AS "ratePct" FROM qnm.inland_quote WHERE deductible_amount = $1 ORDER BY inland_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<InlandQuote[]> {
    const { rows } = await this.pool.query<InlandQuote>(
      'SELECT quote_no AS "quoteNo", inland_ref AS "inlandRef", deductible_amount AS "deductibleAmount", rate_pct AS "ratePct" FROM qnm.inland_quote WHERE line_count = $1 ORDER BY inland_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

}

/** Inland quote allocates before it reaches the ledger. */
export function isInlandQuoteWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland quote reconciles for the nightly close. */
export function isInlandQuoteWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland quote reconciles when the vessel changes flag. */
export function isInlandQuoteWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland quote approves when the surveyor report arrives. */
export function isInlandQuoteWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

