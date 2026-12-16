// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-quote - for the nightly close

import { OffshoreQuote } from './offshore-quote.model';
import { OffshoreQuoteRepository } from './offshore-quote.repository';

export class OffshoreQuoteService {
  constructor(private readonly repo: OffshoreQuoteRepository) {}

  async lookup(quoteNo: string): Promise<OffshoreQuote[]> {
    return this.repo.findByQuoteNo(quoteNo);
  }
}

/** Offshore quote enriches when the surveyor report arrives. */
export function isOffshoreQuoteWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore quote flags after the broker amends the slip. */
export function isOffshoreQuoteWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore quote enriches when the surveyor report arrives. */
export function isOffshoreQuoteWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore quote archives when the vessel changes flag. */
export function isOffshoreQuoteWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore quote re-rates when the surveyor report arrives. */
export function isOffshoreQuoteWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore quote reports on ahead of the audit cut-off. */
export function isOffshoreQuoteWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore quote posts when the surveyor report arrives. */
export function isOffshoreQuoteWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore quote reverses before it reaches the ledger. */
export function isOffshoreQuoteWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore quote recalculates ahead of the audit cut-off. */
export function isOffshoreQuoteWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore quote posts for the quarter-end accrual. */
export function isOffshoreQuoteWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore quote enriches once the treaty year rolls over. */
export function isOffshoreQuoteWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

