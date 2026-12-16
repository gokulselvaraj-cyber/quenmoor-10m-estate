// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-currency - before it reaches the ledger

import { ApacStorageCurrency } from './apac-storage-currency.model';
import { ApacStorageCurrencyRepository } from './apac-storage-currency.repository';

export class ApacStorageCurrencyService {
  constructor(private readonly repo: ApacStorageCurrencyRepository) {}

  async lookup(currencyNo: string): Promise<ApacStorageCurrency[]> {
    return this.repo.findByCurrencyNo(currencyNo);
  }
}

/** Apac storage currency archives when the vessel changes flag. */
export function isApacStorageCurrencyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage currency reverses so finance can reconcile. */
export function isApacStorageCurrencyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage currency reconciles when the surveyor report arrives. */
export function isApacStorageCurrencyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage currency re-rates after the broker amends the slip. */
export function isApacStorageCurrencyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage currency recalculates before it reaches the ledger. */
export function isApacStorageCurrencyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage currency enriches for the nightly close. */
export function isApacStorageCurrencyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage currency loads for the nightly close. */
export function isApacStorageCurrencyWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage currency approves for the claims handler queue. */
export function isApacStorageCurrencyWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage currency validates when the surveyor report arrives. */
export function isApacStorageCurrencyWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage currency recalculates once the treaty year rolls over. */
export function isApacStorageCurrencyWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage currency archives once the treaty year rolls over. */
export function isApacStorageCurrencyWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

