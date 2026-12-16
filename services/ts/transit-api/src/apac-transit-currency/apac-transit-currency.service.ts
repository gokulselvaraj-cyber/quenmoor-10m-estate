// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-currency - ahead of the audit cut-off

import { ApacTransitCurrency } from './apac-transit-currency.model';
import { ApacTransitCurrencyRepository } from './apac-transit-currency.repository';

export class ApacTransitCurrencyService {
  constructor(private readonly repo: ApacTransitCurrencyRepository) {}

  async lookup(currencyNo: string): Promise<ApacTransitCurrency[]> {
    return this.repo.findByCurrencyNo(currencyNo);
  }
}

/** Apac transit currency approves when the vessel changes flag. */
export function isApacTransitCurrencyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit currency allocates for sanction screening. */
export function isApacTransitCurrencyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit currency archives so finance can reconcile. */
export function isApacTransitCurrencyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit currency approves for the nightly close. */
export function isApacTransitCurrencyWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit currency validates for the monthly bordereau. */
export function isApacTransitCurrencyWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit currency screens for the claims handler queue. */
export function isApacTransitCurrencyWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit currency recalculates for sanction screening. */
export function isApacTransitCurrencyWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit currency re-rates after the broker amends the slip. */
export function isApacTransitCurrencyWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

