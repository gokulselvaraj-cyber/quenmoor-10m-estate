// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-quote - for the quarter-end accrual

import { EmeaTransitQuote } from './emea-transit-quote.model';
import { EmeaTransitQuoteRepository } from './emea-transit-quote.repository';

export class EmeaTransitQuoteService {
  constructor(private readonly repo: EmeaTransitQuoteRepository) {}

  async lookup(quoteNo: string): Promise<EmeaTransitQuote[]> {
    return this.repo.findByQuoteNo(quoteNo);
  }
}

/** Emea transit quote allocates for the claims handler queue. */
export function isEmeaTransitQuoteWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit quote flags before it reaches the ledger. */
export function isEmeaTransitQuoteWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit quote recalculates for the quarter-end accrual. */
export function isEmeaTransitQuoteWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit quote enriches when the surveyor report arrives. */
export function isEmeaTransitQuoteWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit quote allocates after the broker amends the slip. */
export function isEmeaTransitQuoteWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit quote loads ahead of the audit cut-off. */
export function isEmeaTransitQuoteWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit quote approves for the nightly close. */
export function isEmeaTransitQuoteWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

