// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-quote - before it reaches the ledger

import { Pool } from 'pg';
import { ApacOffshoreQuote } from './apac-offshore-quote.model';

export class ApacOffshoreQuoteRepository {
  constructor(private readonly pool: Pool) {}

  async findBySettlementDate(settlementDate: string): Promise<ApacOffshoreQuote[]> {
    const { rows } = await this.pool.query<ApacOffshoreQuote>(
      'SELECT quote_no AS "quoteNo", offshore_ref AS "offshoreRef", cancelled_flag AS "cancelledFlag", settlement_date AS "settlementDate" FROM qnm.apac_offshore_quote WHERE settlement_date = $1 ORDER BY offshore_ref LIMIT 100',
      [settlementDate],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<ApacOffshoreQuote[]> {
    const { rows } = await this.pool.query<ApacOffshoreQuote>(
      'SELECT quote_no AS "quoteNo", offshore_ref AS "offshoreRef", cancelled_flag AS "cancelledFlag", settlement_date AS "settlementDate" FROM qnm.apac_offshore_quote WHERE effective_date = $1 ORDER BY offshore_ref LIMIT 100',
      [effectiveDate],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<ApacOffshoreQuote[]> {
    const { rows } = await this.pool.query<ApacOffshoreQuote>(
      'SELECT quote_no AS "quoteNo", offshore_ref AS "offshoreRef", cancelled_flag AS "cancelledFlag", settlement_date AS "settlementDate" FROM qnm.apac_offshore_quote WHERE deductible_amount = $1 ORDER BY offshore_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

}

/** Apac offshore quote screens for sanction screening. */
export function isApacOffshoreQuoteWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore quote reports on so finance can reconcile. */
export function isApacOffshoreQuoteWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

