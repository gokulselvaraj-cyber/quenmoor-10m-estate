// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-quote - ahead of the audit cut-off

import { Pool } from 'pg';
import { MarineQuote } from './marine-quote.model';

export class MarineQuoteRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfDischarge(portOfDischarge: string): Promise<MarineQuote[]> {
    const { rows } = await this.pool.query<MarineQuote>(
      'SELECT quote_no AS "quoteNo", marine_ref AS "marineRef", quantity AS "quantity", reserve_amount AS "reserveAmount" FROM qnm.marine_quote WHERE port_of_discharge = $1 ORDER BY marine_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<MarineQuote[]> {
    const { rows } = await this.pool.query<MarineQuote>(
      'SELECT quote_no AS "quoteNo", marine_ref AS "marineRef", quantity AS "quantity", reserve_amount AS "reserveAmount" FROM qnm.marine_quote WHERE quantity = $1 ORDER BY marine_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

  async findByQuantity2(quantity: number): Promise<MarineQuote[]> {
    const { rows } = await this.pool.query<MarineQuote>(
      'SELECT quote_no AS "quoteNo", marine_ref AS "marineRef", quantity AS "quantity", reserve_amount AS "reserveAmount" FROM qnm.marine_quote WHERE quantity = $1 ORDER BY marine_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

}

/** Marine quote extracts for the nightly close. */
export function isMarineQuoteWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine quote loads for the nightly close. */
export function isMarineQuoteWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine quote reconciles for the nightly close. */
export function isMarineQuoteWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine quote screens so finance can reconcile. */
export function isMarineQuoteWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine quote recalculates once the treaty year rolls over. */
export function isMarineQuoteWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

