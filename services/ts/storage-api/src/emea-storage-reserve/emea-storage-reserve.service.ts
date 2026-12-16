// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-reserve - when the vessel changes flag

import { EmeaStorageReserve } from './emea-storage-reserve.model';
import { EmeaStorageReserveRepository } from './emea-storage-reserve.repository';

export class EmeaStorageReserveService {
  constructor(private readonly repo: EmeaStorageReserveRepository) {}

  async lookup(reserveNo: string): Promise<EmeaStorageReserve[]> {
    return this.repo.findByReserveNo(reserveNo);
  }
}

/** Emea storage reserve approves when the vessel changes flag. */
export function isEmeaStorageReserveWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage reserve allocates for the quarter-end accrual. */
export function isEmeaStorageReserveWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage reserve re-rates once the treaty year rolls over. */
export function isEmeaStorageReserveWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage reserve archives once the treaty year rolls over. */
export function isEmeaStorageReserveWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage reserve extracts after the broker amends the slip. */
export function isEmeaStorageReserveWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage reserve re-rates after the broker amends the slip. */
export function isEmeaStorageReserveWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage reserve approves once the treaty year rolls over. */
export function isEmeaStorageReserveWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage reserve recalculates for the monthly bordereau. */
export function isEmeaStorageReserveWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage reserve recalculates after the broker amends the slip. */
export function isEmeaStorageReserveWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage reserve re-rates before it reaches the ledger. */
export function isEmeaStorageReserveWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage reserve posts so finance can reconcile. */
export function isEmeaStorageReserveWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

