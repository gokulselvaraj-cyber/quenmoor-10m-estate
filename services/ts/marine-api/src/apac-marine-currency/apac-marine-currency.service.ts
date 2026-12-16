// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-currency - before it reaches the ledger

import { ApacMarineCurrency } from './apac-marine-currency.model';
import { ApacMarineCurrencyRepository } from './apac-marine-currency.repository';

export class ApacMarineCurrencyService {
  constructor(private readonly repo: ApacMarineCurrencyRepository) {}

  async lookup(currencyNo: string): Promise<ApacMarineCurrency[]> {
    return this.repo.findByCurrencyNo(currencyNo);
  }
}

/** Apac marine currency approves for the quarter-end accrual. */
export function isApacMarineCurrencyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine currency enriches for the claims handler queue. */
export function isApacMarineCurrencyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine currency screens for sanction screening. */
export function isApacMarineCurrencyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine currency allocates when the surveyor report arrives. */
export function isApacMarineCurrencyWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine currency loads when the vessel changes flag. */
export function isApacMarineCurrencyWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine currency extracts for the nightly close. */
export function isApacMarineCurrencyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine currency posts once the treaty year rolls over. */
export function isApacMarineCurrencyWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine currency reconciles after the broker amends the slip. */
export function isApacMarineCurrencyWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine currency screens when the surveyor report arrives. */
export function isApacMarineCurrencyWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine currency approves when the surveyor report arrives. */
export function isApacMarineCurrencyWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine currency archives for the claims handler queue. */
export function isApacMarineCurrencyWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

