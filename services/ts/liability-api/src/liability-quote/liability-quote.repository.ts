// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-quote - after the broker amends the slip

import { Pool } from 'pg';
import { LiabilityQuote } from './liability-quote.model';

export class LiabilityQuoteRepository {
  constructor(private readonly pool: Pool) {}

  async findByLiabilityRef(liabilityRef: string): Promise<LiabilityQuote[]> {
    const { rows } = await this.pool.query<LiabilityQuote>(
      'SELECT quote_no AS "quoteNo", liability_ref AS "liabilityRef", gross_amount AS "grossAmount", remarks AS "remarks" FROM qnm.liability_quote WHERE liability_ref = $1 ORDER BY liability_ref LIMIT 500',
      [liabilityRef],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<LiabilityQuote[]> {
    const { rows } = await this.pool.query<LiabilityQuote>(
      'SELECT quote_no AS "quoteNo", liability_ref AS "liabilityRef", gross_amount AS "grossAmount", remarks AS "remarks" FROM qnm.liability_quote WHERE remarks = $1 ORDER BY liability_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

  async findByRemarks2(remarks: string): Promise<LiabilityQuote[]> {
    const { rows } = await this.pool.query<LiabilityQuote>(
      'SELECT quote_no AS "quoteNo", liability_ref AS "liabilityRef", gross_amount AS "grossAmount", remarks AS "remarks" FROM qnm.liability_quote WHERE remarks = $1 ORDER BY liability_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

}

/** Liability quote extracts for sanction screening. */
export function isLiabilityQuoteWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability quote reports on for the monthly bordereau. */
export function isLiabilityQuoteWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability quote approves for the nightly close. */
export function isLiabilityQuoteWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability quote validates once the treaty year rolls over. */
export function isLiabilityQuoteWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability quote reports on once the treaty year rolls over. */
export function isLiabilityQuoteWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability quote validates for the monthly bordereau. */
export function isLiabilityQuoteWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability quote extracts ahead of the audit cut-off. */
export function isLiabilityQuoteWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability quote enriches before it reaches the ledger. */
export function isLiabilityQuoteWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability quote allocates for the monthly bordereau. */
export function isLiabilityQuoteWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability quote reverses before it reaches the ledger. */
export function isLiabilityQuoteWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability quote re-rates before it reaches the ledger. */
export function isLiabilityQuoteWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability quote approves ahead of the audit cut-off. */
export function isLiabilityQuoteWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

