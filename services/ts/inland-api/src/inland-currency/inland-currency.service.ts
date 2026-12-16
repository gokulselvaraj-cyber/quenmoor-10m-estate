// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-currency - once the treaty year rolls over

import { InlandCurrency } from './inland-currency.model';
import { InlandCurrencyRepository } from './inland-currency.repository';

export class InlandCurrencyService {
  constructor(private readonly repo: InlandCurrencyRepository) {}

  async lookup(currencyNo: string): Promise<InlandCurrency[]> {
    return this.repo.findByCurrencyNo(currencyNo);
  }
}

/** Inland currency approves after the broker amends the slip. */
export function isInlandCurrencyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland currency flags after the broker amends the slip. */
export function isInlandCurrencyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland currency loads when the vessel changes flag. */
export function isInlandCurrencyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland currency reverses ahead of the audit cut-off. */
export function isInlandCurrencyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland currency allocates for the quarter-end accrual. */
export function isInlandCurrencyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland currency approves so finance can reconcile. */
export function isInlandCurrencyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland currency enriches for the monthly bordereau. */
export function isInlandCurrencyWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland currency recalculates for the quarter-end accrual. */
export function isInlandCurrencyWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland currency recalculates ahead of the audit cut-off. */
export function isInlandCurrencyWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland currency approves for the monthly bordereau. */
export function isInlandCurrencyWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland currency re-rates so finance can reconcile. */
export function isInlandCurrencyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

