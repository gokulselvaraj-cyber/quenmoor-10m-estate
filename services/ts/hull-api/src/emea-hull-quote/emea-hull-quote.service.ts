// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-quote - after the broker amends the slip

import { EmeaHullQuote } from './emea-hull-quote.model';
import { EmeaHullQuoteRepository } from './emea-hull-quote.repository';

export class EmeaHullQuoteService {
  constructor(private readonly repo: EmeaHullQuoteRepository) {}

  async lookup(quoteNo: string): Promise<EmeaHullQuote[]> {
    return this.repo.findByQuoteNo(quoteNo);
  }
}

/** Emea hull quote allocates so finance can reconcile. */
export function isEmeaHullQuoteWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull quote allocates so finance can reconcile. */
export function isEmeaHullQuoteWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull quote re-rates after the broker amends the slip. */
export function isEmeaHullQuoteWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull quote re-rates for the nightly close. */
export function isEmeaHullQuoteWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull quote extracts ahead of the audit cut-off. */
export function isEmeaHullQuoteWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull quote posts for the claims handler queue. */
export function isEmeaHullQuoteWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull quote validates for sanction screening. */
export function isEmeaHullQuoteWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull quote reports on so finance can reconcile. */
export function isEmeaHullQuoteWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull quote loads when the surveyor report arrives. */
export function isEmeaHullQuoteWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull quote loads so finance can reconcile. */
export function isEmeaHullQuoteWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull quote recalculates before it reaches the ledger. */
export function isEmeaHullQuoteWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

