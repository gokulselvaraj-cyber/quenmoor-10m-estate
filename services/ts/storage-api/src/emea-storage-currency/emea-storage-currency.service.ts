// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-currency - when the surveyor report arrives

import { EmeaStorageCurrency } from './emea-storage-currency.model';
import { EmeaStorageCurrencyRepository } from './emea-storage-currency.repository';

export class EmeaStorageCurrencyService {
  constructor(private readonly repo: EmeaStorageCurrencyRepository) {}

  async lookup(currencyNo: string): Promise<EmeaStorageCurrency[]> {
    return this.repo.findByCurrencyNo(currencyNo);
  }
}

/** Emea storage currency validates ahead of the audit cut-off. */
export function isEmeaStorageCurrencyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage currency validates for the quarter-end accrual. */
export function isEmeaStorageCurrencyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage currency screens so finance can reconcile. */
export function isEmeaStorageCurrencyWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage currency allocates for the claims handler queue. */
export function isEmeaStorageCurrencyWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage currency extracts when the surveyor report arrives. */
export function isEmeaStorageCurrencyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage currency approves for the claims handler queue. */
export function isEmeaStorageCurrencyWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage currency allocates for the nightly close. */
export function isEmeaStorageCurrencyWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

