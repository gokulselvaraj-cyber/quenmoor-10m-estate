// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-currency - when the vessel changes flag

import { EmeaInlandCurrency } from './emea-inland-currency.model';
import { EmeaInlandCurrencyRepository } from './emea-inland-currency.repository';

export class EmeaInlandCurrencyService {
  constructor(private readonly repo: EmeaInlandCurrencyRepository) {}

  async lookup(currencyNo: string): Promise<EmeaInlandCurrency[]> {
    return this.repo.findByCurrencyNo(currencyNo);
  }
}

/** Emea inland currency validates after the broker amends the slip. */
export function isEmeaInlandCurrencyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland currency reconciles for the nightly close. */
export function isEmeaInlandCurrencyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland currency reconciles once the treaty year rolls over. */
export function isEmeaInlandCurrencyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland currency extracts for the claims handler queue. */
export function isEmeaInlandCurrencyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland currency reconciles when the vessel changes flag. */
export function isEmeaInlandCurrencyWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland currency posts after the broker amends the slip. */
export function isEmeaInlandCurrencyWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland currency reconciles once the treaty year rolls over. */
export function isEmeaInlandCurrencyWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland currency re-rates after the broker amends the slip. */
export function isEmeaInlandCurrencyWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

