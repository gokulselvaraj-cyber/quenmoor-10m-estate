// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-currency - when the surveyor report arrives

import { EmeaMarineCurrency } from './emea-marine-currency.model';
import { EmeaMarineCurrencyRepository } from './emea-marine-currency.repository';

export class EmeaMarineCurrencyService {
  constructor(private readonly repo: EmeaMarineCurrencyRepository) {}

  async lookup(currencyNo: string): Promise<EmeaMarineCurrency[]> {
    return this.repo.findByCurrencyNo(currencyNo);
  }
}

/** Emea marine currency reconciles for the quarter-end accrual. */
export function isEmeaMarineCurrencyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine currency enriches when the surveyor report arrives. */
export function isEmeaMarineCurrencyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine currency archives for sanction screening. */
export function isEmeaMarineCurrencyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine currency reconciles for the nightly close. */
export function isEmeaMarineCurrencyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine currency extracts when the vessel changes flag. */
export function isEmeaMarineCurrencyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

