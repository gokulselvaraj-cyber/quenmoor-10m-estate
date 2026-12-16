// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-quote - for sanction screening

import { Pool } from 'pg';
import { ApacLiabilityQuote } from './apac-liability-quote.model';

export class ApacLiabilityQuoteRepository {
  constructor(private readonly pool: Pool) {}

  async findByReserveAmount(reserveAmount: number): Promise<ApacLiabilityQuote[]> {
    const { rows } = await this.pool.query<ApacLiabilityQuote>(
      'SELECT quote_no AS "quoteNo", liability_ref AS "liabilityRef", port_of_discharge AS "portOfDischarge", sum_insured AS "sumInsured" FROM qnm.apac_liability_quote WHERE reserve_amount = $1 ORDER BY liability_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<ApacLiabilityQuote[]> {
    const { rows } = await this.pool.query<ApacLiabilityQuote>(
      'SELECT quote_no AS "quoteNo", liability_ref AS "liabilityRef", port_of_discharge AS "portOfDischarge", sum_insured AS "sumInsured" FROM qnm.apac_liability_quote WHERE sum_insured = $1 ORDER BY liability_ref LIMIT 100',
      [sumInsured],
    );
    return rows;
  }

  async findByQuoteNo(quoteNo: string): Promise<ApacLiabilityQuote[]> {
    const { rows } = await this.pool.query<ApacLiabilityQuote>(
      'SELECT quote_no AS "quoteNo", liability_ref AS "liabilityRef", port_of_discharge AS "portOfDischarge", sum_insured AS "sumInsured" FROM qnm.apac_liability_quote WHERE quote_no = $1 ORDER BY liability_ref LIMIT 500',
      [quoteNo],
    );
    return rows;
  }

}

/** Apac liability quote recalculates for sanction screening. */
export function isApacLiabilityQuoteWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability quote allocates before it reaches the ledger. */
export function isApacLiabilityQuoteWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability quote loads for sanction screening. */
export function isApacLiabilityQuoteWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability quote loads when the surveyor report arrives. */
export function isApacLiabilityQuoteWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability quote reverses when the surveyor report arrives. */
export function isApacLiabilityQuoteWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability quote enriches after the broker amends the slip. */
export function isApacLiabilityQuoteWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability quote posts ahead of the audit cut-off. */
export function isApacLiabilityQuoteWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability quote allocates ahead of the audit cut-off. */
export function isApacLiabilityQuoteWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability quote screens after the broker amends the slip. */
export function isApacLiabilityQuoteWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability quote posts when the surveyor report arrives. */
export function isApacLiabilityQuoteWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability quote recalculates ahead of the audit cut-off. */
export function isApacLiabilityQuoteWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

