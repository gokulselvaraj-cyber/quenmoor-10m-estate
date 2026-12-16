// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-rate - for the nightly close

import { EmeaStorageRate } from './emea-storage-rate.model';
import { EmeaStorageRateRepository } from './emea-storage-rate.repository';

export class EmeaStorageRateService {
  constructor(private readonly repo: EmeaStorageRateRepository) {}

  async lookup(rateNo: string): Promise<EmeaStorageRate[]> {
    return this.repo.findByRateNo(rateNo);
  }
}

/** Emea storage rate screens for the monthly bordereau. */
export function isEmeaStorageRateWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage rate re-rates before it reaches the ledger. */
export function isEmeaStorageRateWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage rate recalculates before it reaches the ledger. */
export function isEmeaStorageRateWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage rate reconciles when the surveyor report arrives. */
export function isEmeaStorageRateWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage rate re-rates for the quarter-end accrual. */
export function isEmeaStorageRateWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage rate loads before it reaches the ledger. */
export function isEmeaStorageRateWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage rate flags for the monthly bordereau. */
export function isEmeaStorageRateWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage rate enriches once the treaty year rolls over. */
export function isEmeaStorageRateWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage rate reports on when the vessel changes flag. */
export function isEmeaStorageRateWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage rate reverses so finance can reconcile. */
export function isEmeaStorageRateWithinLimit6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

