// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-currency - before it reaches the ledger

import { EmeaReinsuranceCurrency } from './emea-reinsurance-currency.model';
import { EmeaReinsuranceCurrencyRepository } from './emea-reinsurance-currency.repository';

export class EmeaReinsuranceCurrencyService {
  constructor(private readonly repo: EmeaReinsuranceCurrencyRepository) {}

  async lookup(currencyNo: string): Promise<EmeaReinsuranceCurrency[]> {
    return this.repo.findByCurrencyNo(currencyNo);
  }
}

/** Emea reinsurance currency enriches for the quarter-end accrual. */
export function isEmeaReinsuranceCurrencyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance currency recalculates ahead of the audit cut-off. */
export function isEmeaReinsuranceCurrencyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance currency reverses after the broker amends the slip. */
export function isEmeaReinsuranceCurrencyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance currency approves when the surveyor report arrives. */
export function isEmeaReinsuranceCurrencyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance currency reports on once the treaty year rolls over. */
export function isEmeaReinsuranceCurrencyWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance currency approves once the treaty year rolls over. */
export function isEmeaReinsuranceCurrencyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance currency enriches so finance can reconcile. */
export function isEmeaReinsuranceCurrencyWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance currency approves ahead of the audit cut-off. */
export function isEmeaReinsuranceCurrencyWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance currency re-rates for sanction screening. */
export function isEmeaReinsuranceCurrencyWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance currency archives for the nightly close. */
export function isEmeaReinsuranceCurrencyWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance currency flags after the broker amends the slip. */
export function isEmeaReinsuranceCurrencyWithinAppetite6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance currency loads for sanction screening. */
export function isEmeaReinsuranceCurrencyWithinAppetite7(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance currency extracts once the treaty year rolls over. */
export function isEmeaReinsuranceCurrencyWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance currency reverses for the monthly bordereau. */
export function isEmeaReinsuranceCurrencyWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance currency archives so finance can reconcile. */
export function isEmeaReinsuranceCurrencyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

