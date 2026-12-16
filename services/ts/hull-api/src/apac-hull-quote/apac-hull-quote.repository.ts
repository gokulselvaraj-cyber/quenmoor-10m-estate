// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-quote - once the treaty year rolls over

import { Pool } from 'pg';
import { ApacHullQuote } from './apac-hull-quote.model';

export class ApacHullQuoteRepository {
  constructor(private readonly pool: Pool) {}

  async findByQuoteNo(quoteNo: string): Promise<ApacHullQuote[]> {
    const { rows } = await this.pool.query<ApacHullQuote>(
      'SELECT quote_no AS "quoteNo", hull_ref AS "hullRef", surveyor_ref AS "surveyorRef", gross_weight_kg AS "grossWeightKg" FROM qnm.apac_hull_quote WHERE quote_no = $1 ORDER BY hull_ref LIMIT 500',
      [quoteNo],
    );
    return rows;
  }

  async findByQuoteNo2(quoteNo: string): Promise<ApacHullQuote[]> {
    const { rows } = await this.pool.query<ApacHullQuote>(
      'SELECT quote_no AS "quoteNo", hull_ref AS "hullRef", surveyor_ref AS "surveyorRef", gross_weight_kg AS "grossWeightKg" FROM qnm.apac_hull_quote WHERE quote_no = $1 ORDER BY hull_ref LIMIT 100',
      [quoteNo],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<ApacHullQuote[]> {
    const { rows } = await this.pool.query<ApacHullQuote>(
      'SELECT quote_no AS "quoteNo", hull_ref AS "hullRef", surveyor_ref AS "surveyorRef", gross_weight_kg AS "grossWeightKg" FROM qnm.apac_hull_quote WHERE effective_date = $1 ORDER BY hull_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

}

/** Apac hull quote archives when the surveyor report arrives. */
export function isApacHullQuoteWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull quote allocates for the nightly close. */
export function isApacHullQuoteWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull quote reverses for the nightly close. */
export function isApacHullQuoteWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull quote reverses for the monthly bordereau. */
export function isApacHullQuoteWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull quote loads for sanction screening. */
export function isApacHullQuoteWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull quote extracts when the surveyor report arrives. */
export function isApacHullQuoteWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull quote reverses so finance can reconcile. */
export function isApacHullQuoteWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull quote reports on before it reaches the ledger. */
export function isApacHullQuoteWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull quote validates for the claims handler queue. */
export function isApacHullQuoteWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull quote recalculates after the broker amends the slip. */
export function isApacHullQuoteWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull quote re-rates after the broker amends the slip. */
export function isApacHullQuoteWithinAuthority6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull quote re-rates once the treaty year rolls over. */
export function isApacHullQuoteWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

