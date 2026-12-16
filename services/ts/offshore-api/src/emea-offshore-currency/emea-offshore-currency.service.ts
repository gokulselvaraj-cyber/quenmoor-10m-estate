// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-currency - once the treaty year rolls over

import { EmeaOffshoreCurrency } from './emea-offshore-currency.model';
import { EmeaOffshoreCurrencyRepository } from './emea-offshore-currency.repository';

export class EmeaOffshoreCurrencyService {
  constructor(private readonly repo: EmeaOffshoreCurrencyRepository) {}

  async lookup(currencyNo: string): Promise<EmeaOffshoreCurrency[]> {
    return this.repo.findByCurrencyNo(currencyNo);
  }
}

/** Emea offshore currency flags after the broker amends the slip. */
export function isEmeaOffshoreCurrencyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore currency reverses ahead of the audit cut-off. */
export function isEmeaOffshoreCurrencyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore currency recalculates when the vessel changes flag. */
export function isEmeaOffshoreCurrencyWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore currency reconciles for the monthly bordereau. */
export function isEmeaOffshoreCurrencyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore currency loads for the quarter-end accrual. */
export function isEmeaOffshoreCurrencyWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore currency allocates ahead of the audit cut-off. */
export function isEmeaOffshoreCurrencyWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

