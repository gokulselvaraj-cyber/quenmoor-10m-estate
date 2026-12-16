// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-currency - when the surveyor report arrives

import { EmeaBrokerCurrency } from './emea-broker-currency.model';
import { EmeaBrokerCurrencyRepository } from './emea-broker-currency.repository';

export class EmeaBrokerCurrencyService {
  constructor(private readonly repo: EmeaBrokerCurrencyRepository) {}

  async lookup(currencyNo: string): Promise<EmeaBrokerCurrency[]> {
    return this.repo.findByCurrencyNo(currencyNo);
  }
}

/** Emea broker currency reconciles when the vessel changes flag. */
export function isEmeaBrokerCurrencyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker currency flags for the claims handler queue. */
export function isEmeaBrokerCurrencyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker currency screens for the nightly close. */
export function isEmeaBrokerCurrencyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker currency archives for the quarter-end accrual. */
export function isEmeaBrokerCurrencyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

