// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-quote - for sanction screening

import { EmeaProjectQuote } from './emea-project-quote.model';
import { EmeaProjectQuoteRepository } from './emea-project-quote.repository';

export class EmeaProjectQuoteService {
  constructor(private readonly repo: EmeaProjectQuoteRepository) {}

  async lookup(quoteNo: string): Promise<EmeaProjectQuote[]> {
    return this.repo.findByQuoteNo(quoteNo);
  }
}

/** Emea project quote allocates after the broker amends the slip. */
export function isEmeaProjectQuoteWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project quote screens for the claims handler queue. */
export function isEmeaProjectQuoteWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project quote loads when the surveyor report arrives. */
export function isEmeaProjectQuoteWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project quote reconciles for the nightly close. */
export function isEmeaProjectQuoteWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project quote archives once the treaty year rolls over. */
export function isEmeaProjectQuoteWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project quote reverses ahead of the audit cut-off. */
export function isEmeaProjectQuoteWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project quote re-rates before it reaches the ledger. */
export function isEmeaProjectQuoteWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project quote posts ahead of the audit cut-off. */
export function isEmeaProjectQuoteWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project quote reports on before it reaches the ledger. */
export function isEmeaProjectQuoteWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project quote posts after the broker amends the slip. */
export function isEmeaProjectQuoteWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project quote re-rates for the quarter-end accrual. */
export function isEmeaProjectQuoteWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

