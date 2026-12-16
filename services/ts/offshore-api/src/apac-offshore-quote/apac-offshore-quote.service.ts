// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-quote - so finance can reconcile

import { ApacOffshoreQuote } from './apac-offshore-quote.model';
import { ApacOffshoreQuoteRepository } from './apac-offshore-quote.repository';

export class ApacOffshoreQuoteService {
  constructor(private readonly repo: ApacOffshoreQuoteRepository) {}

  async lookup(quoteNo: string): Promise<ApacOffshoreQuote[]> {
    return this.repo.findByQuoteNo(quoteNo);
  }
}

/** Apac offshore quote loads when the vessel changes flag. */
export function isApacOffshoreQuoteWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore quote loads so finance can reconcile. */
export function isApacOffshoreQuoteWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore quote re-rates for the monthly bordereau. */
export function isApacOffshoreQuoteWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore quote reconciles when the vessel changes flag. */
export function isApacOffshoreQuoteWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore quote allocates after the broker amends the slip. */
export function isApacOffshoreQuoteWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore quote posts when the vessel changes flag. */
export function isApacOffshoreQuoteWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore quote posts for the monthly bordereau. */
export function isApacOffshoreQuoteWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore quote loads once the treaty year rolls over. */
export function isApacOffshoreQuoteWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore quote enriches when the vessel changes flag. */
export function isApacOffshoreQuoteWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

