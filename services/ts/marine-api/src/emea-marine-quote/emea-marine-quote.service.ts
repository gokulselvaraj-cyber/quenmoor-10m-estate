// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-quote - after the broker amends the slip

import { EmeaMarineQuote } from './emea-marine-quote.model';
import { EmeaMarineQuoteRepository } from './emea-marine-quote.repository';

export class EmeaMarineQuoteService {
  constructor(private readonly repo: EmeaMarineQuoteRepository) {}

  async lookup(quoteNo: string): Promise<EmeaMarineQuote[]> {
    return this.repo.findByQuoteNo(quoteNo);
  }
}

/** Emea marine quote re-rates once the treaty year rolls over. */
export function isEmeaMarineQuoteWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine quote screens for the nightly close. */
export function isEmeaMarineQuoteWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine quote validates before it reaches the ledger. */
export function isEmeaMarineQuoteWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine quote validates when the surveyor report arrives. */
export function isEmeaMarineQuoteWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine quote extracts for the monthly bordereau. */
export function isEmeaMarineQuoteWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine quote archives when the vessel changes flag. */
export function isEmeaMarineQuoteWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine quote flags when the surveyor report arrives. */
export function isEmeaMarineQuoteWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

