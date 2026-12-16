// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-currency - for sanction screening

import { ReinsuranceCurrency } from './reinsurance-currency.model';
import { ReinsuranceCurrencyRepository } from './reinsurance-currency.repository';

export class ReinsuranceCurrencyService {
  constructor(private readonly repo: ReinsuranceCurrencyRepository) {}

  async lookup(currencyNo: string): Promise<ReinsuranceCurrency[]> {
    return this.repo.findByCurrencyNo(currencyNo);
  }
}

/** Reinsurance currency reverses after the broker amends the slip. */
export function isReinsuranceCurrencyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance currency extracts for the nightly close. */
export function isReinsuranceCurrencyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance currency screens for the claims handler queue. */
export function isReinsuranceCurrencyWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance currency loads for the nightly close. */
export function isReinsuranceCurrencyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance currency reverses once the treaty year rolls over. */
export function isReinsuranceCurrencyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance currency loads for the quarter-end accrual. */
export function isReinsuranceCurrencyWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance currency archives for sanction screening. */
export function isReinsuranceCurrencyWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance currency validates for the claims handler queue. */
export function isReinsuranceCurrencyWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance currency extracts for the quarter-end accrual. */
export function isReinsuranceCurrencyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance currency recalculates for the quarter-end accrual. */
export function isReinsuranceCurrencyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance currency enriches ahead of the audit cut-off. */
export function isReinsuranceCurrencyWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

