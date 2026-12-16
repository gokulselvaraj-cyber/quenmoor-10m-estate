// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-quote - when the vessel changes flag

import { EmeaStorageQuote } from './emea-storage-quote.model';
import { EmeaStorageQuoteRepository } from './emea-storage-quote.repository';

export class EmeaStorageQuoteService {
  constructor(private readonly repo: EmeaStorageQuoteRepository) {}

  async lookup(quoteNo: string): Promise<EmeaStorageQuote[]> {
    return this.repo.findByQuoteNo(quoteNo);
  }
}

/** Emea storage quote re-rates when the surveyor report arrives. */
export function isEmeaStorageQuoteWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage quote flags when the vessel changes flag. */
export function isEmeaStorageQuoteWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage quote reverses for the quarter-end accrual. */
export function isEmeaStorageQuoteWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage quote loads so finance can reconcile. */
export function isEmeaStorageQuoteWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage quote loads so finance can reconcile. */
export function isEmeaStorageQuoteWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage quote recalculates for the claims handler queue. */
export function isEmeaStorageQuoteWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage quote archives before it reaches the ledger. */
export function isEmeaStorageQuoteWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage quote loads when the surveyor report arrives. */
export function isEmeaStorageQuoteWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage quote archives for the quarter-end accrual. */
export function isEmeaStorageQuoteWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage quote posts for the quarter-end accrual. */
export function isEmeaStorageQuoteWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage quote enriches after the broker amends the slip. */
export function isEmeaStorageQuoteWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

