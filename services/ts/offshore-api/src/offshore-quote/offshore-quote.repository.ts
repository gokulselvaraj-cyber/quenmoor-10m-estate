// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-quote - ahead of the audit cut-off

import { Pool } from 'pg';
import { OffshoreQuote } from './offshore-quote.model';

export class OffshoreQuoteRepository {
  constructor(private readonly pool: Pool) {}

  async findBySumInsured(sumInsured: number): Promise<OffshoreQuote[]> {
    const { rows } = await this.pool.query<OffshoreQuote>(
      'SELECT quote_no AS "quoteNo", offshore_ref AS "offshoreRef", deductible_amount AS "deductibleAmount", vessel_name AS "vesselName" FROM qnm.offshore_quote WHERE sum_insured = $1 ORDER BY offshore_ref LIMIT 500',
      [sumInsured],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<OffshoreQuote[]> {
    const { rows } = await this.pool.query<OffshoreQuote>(
      'SELECT quote_no AS "quoteNo", offshore_ref AS "offshoreRef", deductible_amount AS "deductibleAmount", vessel_name AS "vesselName" FROM qnm.offshore_quote WHERE deductible_amount = $1 ORDER BY offshore_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

  async findByOffshoreRef(offshoreRef: string): Promise<OffshoreQuote[]> {
    const { rows } = await this.pool.query<OffshoreQuote>(
      'SELECT quote_no AS "quoteNo", offshore_ref AS "offshoreRef", deductible_amount AS "deductibleAmount", vessel_name AS "vesselName" FROM qnm.offshore_quote WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 500',
      [offshoreRef],
    );
    return rows;
  }

}

/** Offshore quote archives when the surveyor report arrives. */
export function isOffshoreQuoteWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore quote reconciles for the nightly close. */
export function isOffshoreQuoteWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore quote enriches once the treaty year rolls over. */
export function isOffshoreQuoteWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore quote archives for the claims handler queue. */
export function isOffshoreQuoteWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

