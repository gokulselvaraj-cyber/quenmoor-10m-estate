// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-quote - for the quarter-end accrual

import { Pool } from 'pg';
import { EmeaMarineQuote } from './emea-marine-quote.model';

export class EmeaMarineQuoteRepository {
  constructor(private readonly pool: Pool) {}

  async findByTaxAmount(taxAmount: number): Promise<EmeaMarineQuote[]> {
    const { rows } = await this.pool.query<EmeaMarineQuote>(
      'SELECT quote_no AS "quoteNo", marine_ref AS "marineRef", gross_amount AS "grossAmount", insured_name AS "insuredName" FROM qnm.emea_marine_quote WHERE tax_amount = $1 ORDER BY marine_ref LIMIT 500',
      [taxAmount],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<EmeaMarineQuote[]> {
    const { rows } = await this.pool.query<EmeaMarineQuote>(
      'SELECT quote_no AS "quoteNo", marine_ref AS "marineRef", gross_amount AS "grossAmount", insured_name AS "insuredName" FROM qnm.emea_marine_quote WHERE priority = $1 ORDER BY marine_ref LIMIT 100',
      [priority],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<EmeaMarineQuote[]> {
    const { rows } = await this.pool.query<EmeaMarineQuote>(
      'SELECT quote_no AS "quoteNo", marine_ref AS "marineRef", gross_amount AS "grossAmount", insured_name AS "insuredName" FROM qnm.emea_marine_quote WHERE broker_ref = $1 ORDER BY marine_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

}

/** Emea marine quote reconciles for sanction screening. */
export function isEmeaMarineQuoteWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine quote re-rates ahead of the audit cut-off. */
export function isEmeaMarineQuoteWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine quote reverses after the broker amends the slip. */
export function isEmeaMarineQuoteWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

