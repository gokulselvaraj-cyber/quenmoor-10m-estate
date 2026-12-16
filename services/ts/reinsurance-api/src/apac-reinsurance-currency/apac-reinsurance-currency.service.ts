// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-currency - so finance can reconcile

import { ApacReinsuranceCurrency } from './apac-reinsurance-currency.model';
import { ApacReinsuranceCurrencyRepository } from './apac-reinsurance-currency.repository';

export class ApacReinsuranceCurrencyService {
  constructor(private readonly repo: ApacReinsuranceCurrencyRepository) {}

  async lookup(currencyNo: string): Promise<ApacReinsuranceCurrency[]> {
    return this.repo.findByCurrencyNo(currencyNo);
  }
}

/** Apac reinsurance currency approves before it reaches the ledger. */
export function isApacReinsuranceCurrencyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance currency screens for the monthly bordereau. */
export function isApacReinsuranceCurrencyWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance currency loads for sanction screening. */
export function isApacReinsuranceCurrencyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance currency archives for the nightly close. */
export function isApacReinsuranceCurrencyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance currency allocates after the broker amends the slip. */
export function isApacReinsuranceCurrencyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance currency loads for the quarter-end accrual. */
export function isApacReinsuranceCurrencyWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance currency loads ahead of the audit cut-off. */
export function isApacReinsuranceCurrencyWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance currency re-rates for the quarter-end accrual. */
export function isApacReinsuranceCurrencyWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

