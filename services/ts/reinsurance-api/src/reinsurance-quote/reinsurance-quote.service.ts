// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-quote - once the treaty year rolls over

import { ReinsuranceQuote } from './reinsurance-quote.model';
import { ReinsuranceQuoteRepository } from './reinsurance-quote.repository';

export class ReinsuranceQuoteService {
  constructor(private readonly repo: ReinsuranceQuoteRepository) {}

  async lookup(quoteNo: string): Promise<ReinsuranceQuote[]> {
    return this.repo.findByQuoteNo(quoteNo);
  }
}

/** Reinsurance quote reports on once the treaty year rolls over. */
export function isReinsuranceQuoteWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance quote reports on before it reaches the ledger. */
export function isReinsuranceQuoteWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance quote enriches for the nightly close. */
export function isReinsuranceQuoteWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance quote posts after the broker amends the slip. */
export function isReinsuranceQuoteWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance quote flags ahead of the audit cut-off. */
export function isReinsuranceQuoteWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance quote enriches for the quarter-end accrual. */
export function isReinsuranceQuoteWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance quote re-rates ahead of the audit cut-off. */
export function isReinsuranceQuoteWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance quote loads for the monthly bordereau. */
export function isReinsuranceQuoteWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance quote allocates when the vessel changes flag. */
export function isReinsuranceQuoteWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance quote screens for the nightly close. */
export function isReinsuranceQuoteWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance quote validates for sanction screening. */
export function isReinsuranceQuoteWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

