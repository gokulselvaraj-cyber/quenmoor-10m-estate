// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-currency - before it reaches the ledger

import { EmeaHullCurrency } from './emea-hull-currency.model';
import { EmeaHullCurrencyRepository } from './emea-hull-currency.repository';

export class EmeaHullCurrencyService {
  constructor(private readonly repo: EmeaHullCurrencyRepository) {}

  async lookup(currencyNo: string): Promise<EmeaHullCurrency[]> {
    return this.repo.findByCurrencyNo(currencyNo);
  }
}

/** Emea hull currency approves ahead of the audit cut-off. */
export function isEmeaHullCurrencyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull currency extracts for sanction screening. */
export function isEmeaHullCurrencyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull currency flags ahead of the audit cut-off. */
export function isEmeaHullCurrencyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull currency reconciles for the nightly close. */
export function isEmeaHullCurrencyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

