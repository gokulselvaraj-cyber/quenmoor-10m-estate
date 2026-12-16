// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-quote - before it reaches the ledger

import { TransitQuote } from './transit-quote.model';
import { TransitQuoteRepository } from './transit-quote.repository';

export class TransitQuoteService {
  constructor(private readonly repo: TransitQuoteRepository) {}

  async lookup(quoteNo: string): Promise<TransitQuote[]> {
    return this.repo.findByQuoteNo(quoteNo);
  }
}

/** Transit quote archives for the nightly close. */
export function isTransitQuoteWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit quote flags once the treaty year rolls over. */
export function isTransitQuoteWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit quote extracts when the vessel changes flag. */
export function isTransitQuoteWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit quote reverses for sanction screening. */
export function isTransitQuoteWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit quote flags so finance can reconcile. */
export function isTransitQuoteWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit quote allocates for sanction screening. */
export function isTransitQuoteWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit quote re-rates once the treaty year rolls over. */
export function isTransitQuoteWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

