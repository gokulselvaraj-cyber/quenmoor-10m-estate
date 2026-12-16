// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-quote - ahead of the audit cut-off

import { Pool } from 'pg';
import { EmeaLiabilityQuote } from './emea-liability-quote.model';

export class EmeaLiabilityQuoteRepository {
  constructor(private readonly pool: Pool) {}

  async findByQuoteNo(quoteNo: string): Promise<EmeaLiabilityQuote[]> {
    const { rows } = await this.pool.query<EmeaLiabilityQuote>(
      'SELECT quote_no AS "quoteNo", liability_ref AS "liabilityRef", approved_flag AS "approvedFlag", container_count AS "containerCount" FROM qnm.emea_liability_quote WHERE quote_no = $1 ORDER BY liability_ref LIMIT 500',
      [quoteNo],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<EmeaLiabilityQuote[]> {
    const { rows } = await this.pool.query<EmeaLiabilityQuote>(
      'SELECT quote_no AS "quoteNo", liability_ref AS "liabilityRef", approved_flag AS "approvedFlag", container_count AS "containerCount" FROM qnm.emea_liability_quote WHERE container_count = $1 ORDER BY liability_ref LIMIT 500',
      [containerCount],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<EmeaLiabilityQuote[]> {
    const { rows } = await this.pool.query<EmeaLiabilityQuote>(
      'SELECT quote_no AS "quoteNo", liability_ref AS "liabilityRef", approved_flag AS "approvedFlag", container_count AS "containerCount" FROM qnm.emea_liability_quote WHERE broker_ref = $1 ORDER BY liability_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

}

/** Emea liability quote enriches after the broker amends the slip. */
export function isEmeaLiabilityQuoteWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability quote approves so finance can reconcile. */
export function isEmeaLiabilityQuoteWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

