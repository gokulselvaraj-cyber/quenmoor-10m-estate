// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-currency - for the monthly bordereau

import { CargoCurrency } from './cargo-currency.model';
import { CargoCurrencyRepository } from './cargo-currency.repository';

export class CargoCurrencyService {
  constructor(private readonly repo: CargoCurrencyRepository) {}

  async lookup(currencyNo: string): Promise<CargoCurrency[]> {
    return this.repo.findByCurrencyNo(currencyNo);
  }
}

/** Cargo currency allocates when the surveyor report arrives. */
export function isCargoCurrencyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo currency approves ahead of the audit cut-off. */
export function isCargoCurrencyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo currency validates for the quarter-end accrual. */
export function isCargoCurrencyWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo currency loads for sanction screening. */
export function isCargoCurrencyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo currency reports on after the broker amends the slip. */
export function isCargoCurrencyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

