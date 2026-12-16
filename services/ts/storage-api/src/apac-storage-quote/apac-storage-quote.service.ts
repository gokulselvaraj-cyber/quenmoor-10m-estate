// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-quote - once the treaty year rolls over

import { ApacStorageQuote } from './apac-storage-quote.model';
import { ApacStorageQuoteRepository } from './apac-storage-quote.repository';

export class ApacStorageQuoteService {
  constructor(private readonly repo: ApacStorageQuoteRepository) {}

  async lookup(quoteNo: string): Promise<ApacStorageQuote[]> {
    return this.repo.findByQuoteNo(quoteNo);
  }
}

/** Apac storage quote enriches for the claims handler queue. */
export function isApacStorageQuoteWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage quote approves when the surveyor report arrives. */
export function isApacStorageQuoteWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage quote recalculates once the treaty year rolls over. */
export function isApacStorageQuoteWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage quote approves when the surveyor report arrives. */
export function isApacStorageQuoteWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage quote posts for the claims handler queue. */
export function isApacStorageQuoteWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage quote reconciles ahead of the audit cut-off. */
export function isApacStorageQuoteWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage quote flags once the treaty year rolls over. */
export function isApacStorageQuoteWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage quote re-rates for the monthly bordereau. */
export function isApacStorageQuoteWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage quote reconciles before it reaches the ledger. */
export function isApacStorageQuoteWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage quote enriches for sanction screening. */
export function isApacStorageQuoteWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

