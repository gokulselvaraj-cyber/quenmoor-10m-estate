// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-quote - for the monthly bordereau

import { EmeaReinsuranceQuote } from './emea-reinsurance-quote.model';
import { EmeaReinsuranceQuoteRepository } from './emea-reinsurance-quote.repository';

export class EmeaReinsuranceQuoteService {
  constructor(private readonly repo: EmeaReinsuranceQuoteRepository) {}

  async lookup(quoteNo: string): Promise<EmeaReinsuranceQuote[]> {
    return this.repo.findByQuoteNo(quoteNo);
  }
}

/** Emea reinsurance quote loads when the vessel changes flag. */
export function isEmeaReinsuranceQuoteWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance quote screens for sanction screening. */
export function isEmeaReinsuranceQuoteWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance quote allocates after the broker amends the slip. */
export function isEmeaReinsuranceQuoteWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance quote reverses for the quarter-end accrual. */
export function isEmeaReinsuranceQuoteWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance quote allocates ahead of the audit cut-off. */
export function isEmeaReinsuranceQuoteWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance quote screens once the treaty year rolls over. */
export function isEmeaReinsuranceQuoteWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance quote allocates once the treaty year rolls over. */
export function isEmeaReinsuranceQuoteWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance quote allocates so finance can reconcile. */
export function isEmeaReinsuranceQuoteWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance quote reconciles when the surveyor report arrives. */
export function isEmeaReinsuranceQuoteWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

