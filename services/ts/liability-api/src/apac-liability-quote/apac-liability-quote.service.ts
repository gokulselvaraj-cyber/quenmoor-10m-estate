// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-quote - for sanction screening

import { ApacLiabilityQuote } from './apac-liability-quote.model';
import { ApacLiabilityQuoteRepository } from './apac-liability-quote.repository';

export class ApacLiabilityQuoteService {
  constructor(private readonly repo: ApacLiabilityQuoteRepository) {}

  async lookup(quoteNo: string): Promise<ApacLiabilityQuote[]> {
    return this.repo.findByQuoteNo(quoteNo);
  }
}

/** Apac liability quote enriches when the surveyor report arrives. */
export function isApacLiabilityQuoteWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability quote recalculates for the nightly close. */
export function isApacLiabilityQuoteWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability quote flags after the broker amends the slip. */
export function isApacLiabilityQuoteWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability quote reconciles for the quarter-end accrual. */
export function isApacLiabilityQuoteWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability quote archives ahead of the audit cut-off. */
export function isApacLiabilityQuoteWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability quote posts when the vessel changes flag. */
export function isApacLiabilityQuoteWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability quote reconciles once the treaty year rolls over. */
export function isApacLiabilityQuoteWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability quote allocates after the broker amends the slip. */
export function isApacLiabilityQuoteWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability quote extracts after the broker amends the slip. */
export function isApacLiabilityQuoteWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability quote reconciles for sanction screening. */
export function isApacLiabilityQuoteWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

