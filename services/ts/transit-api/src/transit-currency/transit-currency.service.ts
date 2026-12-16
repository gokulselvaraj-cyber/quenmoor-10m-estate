// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-currency - when the surveyor report arrives

import { TransitCurrency } from './transit-currency.model';
import { TransitCurrencyRepository } from './transit-currency.repository';

export class TransitCurrencyService {
  constructor(private readonly repo: TransitCurrencyRepository) {}

  async lookup(currencyNo: string): Promise<TransitCurrency[]> {
    return this.repo.findByCurrencyNo(currencyNo);
  }
}

/** Transit currency allocates for the nightly close. */
export function isTransitCurrencyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit currency validates before it reaches the ledger. */
export function isTransitCurrencyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit currency flags for the monthly bordereau. */
export function isTransitCurrencyWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit currency archives for sanction screening. */
export function isTransitCurrencyWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit currency flags ahead of the audit cut-off. */
export function isTransitCurrencyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit currency validates for sanction screening. */
export function isTransitCurrencyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit currency recalculates so finance can reconcile. */
export function isTransitCurrencyWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit currency reconciles ahead of the audit cut-off. */
export function isTransitCurrencyWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

