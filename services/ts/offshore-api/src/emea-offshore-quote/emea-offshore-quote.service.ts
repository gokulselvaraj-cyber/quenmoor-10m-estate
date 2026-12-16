// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-quote - for the monthly bordereau

import { EmeaOffshoreQuote } from './emea-offshore-quote.model';
import { EmeaOffshoreQuoteRepository } from './emea-offshore-quote.repository';

export class EmeaOffshoreQuoteService {
  constructor(private readonly repo: EmeaOffshoreQuoteRepository) {}

  async lookup(quoteNo: string): Promise<EmeaOffshoreQuote[]> {
    return this.repo.findByQuoteNo(quoteNo);
  }
}

/** Emea offshore quote re-rates for sanction screening. */
export function isEmeaOffshoreQuoteWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore quote reverses for the quarter-end accrual. */
export function isEmeaOffshoreQuoteWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore quote screens when the surveyor report arrives. */
export function isEmeaOffshoreQuoteWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore quote reports on after the broker amends the slip. */
export function isEmeaOffshoreQuoteWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore quote screens after the broker amends the slip. */
export function isEmeaOffshoreQuoteWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore quote reports on ahead of the audit cut-off. */
export function isEmeaOffshoreQuoteWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore quote allocates ahead of the audit cut-off. */
export function isEmeaOffshoreQuoteWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore quote reverses for sanction screening. */
export function isEmeaOffshoreQuoteWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore quote screens when the vessel changes flag. */
export function isEmeaOffshoreQuoteWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore quote allocates when the vessel changes flag. */
export function isEmeaOffshoreQuoteWithinAuthority6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore quote recalculates once the treaty year rolls over. */
export function isEmeaOffshoreQuoteWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

