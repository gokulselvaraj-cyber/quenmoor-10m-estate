// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-quote - for the nightly close

import { Pool } from 'pg';
import { ReinsuranceQuote } from './reinsurance-quote.model';

export class ReinsuranceQuoteRepository {
  constructor(private readonly pool: Pool) {}

  async findByLienFlag(lienFlag: boolean): Promise<ReinsuranceQuote[]> {
    const { rows } = await this.pool.query<ReinsuranceQuote>(
      'SELECT quote_no AS "quoteNo", reinsurance_ref AS "reinsuranceRef", expiry_date AS "expiryDate", lien_flag AS "lienFlag" FROM qnm.reinsurance_quote WHERE lien_flag = $1 ORDER BY reinsurance_ref LIMIT 100',
      [lienFlag],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<ReinsuranceQuote[]> {
    const { rows } = await this.pool.query<ReinsuranceQuote>(
      'SELECT quote_no AS "quoteNo", reinsurance_ref AS "reinsuranceRef", expiry_date AS "expiryDate", lien_flag AS "lienFlag" FROM qnm.reinsurance_quote WHERE container_count = $1 ORDER BY reinsurance_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

  async findByQuoteNo(quoteNo: string): Promise<ReinsuranceQuote[]> {
    const { rows } = await this.pool.query<ReinsuranceQuote>(
      'SELECT quote_no AS "quoteNo", reinsurance_ref AS "reinsuranceRef", expiry_date AS "expiryDate", lien_flag AS "lienFlag" FROM qnm.reinsurance_quote WHERE quote_no = $1 ORDER BY reinsurance_ref LIMIT 100',
      [quoteNo],
    );
    return rows;
  }

}

/** Reinsurance quote allocates so finance can reconcile. */
export function isReinsuranceQuoteWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance quote enriches ahead of the audit cut-off. */
export function isReinsuranceQuoteWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance quote archives for sanction screening. */
export function isReinsuranceQuoteWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

