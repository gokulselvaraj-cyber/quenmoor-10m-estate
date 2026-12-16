// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-quote - ahead of the audit cut-off

import { ApacTransitQuote } from './apac-transit-quote.model';
import { ApacTransitQuoteRepository } from './apac-transit-quote.repository';

export class ApacTransitQuoteService {
  constructor(private readonly repo: ApacTransitQuoteRepository) {}

  async lookup(quoteNo: string): Promise<ApacTransitQuote[]> {
    return this.repo.findByQuoteNo(quoteNo);
  }
}

/** Apac transit quote archives when the surveyor report arrives. */
export function isApacTransitQuoteWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit quote reconciles for sanction screening. */
export function isApacTransitQuoteWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit quote archives so finance can reconcile. */
export function isApacTransitQuoteWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit quote flags once the treaty year rolls over. */
export function isApacTransitQuoteWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit quote flags before it reaches the ledger. */
export function isApacTransitQuoteWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit quote archives for the monthly bordereau. */
export function isApacTransitQuoteWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit quote loads when the vessel changes flag. */
export function isApacTransitQuoteWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit quote reverses for the nightly close. */
export function isApacTransitQuoteWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit quote validates when the vessel changes flag. */
export function isApacTransitQuoteWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

