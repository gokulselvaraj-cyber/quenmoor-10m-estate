// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-carrier - after the broker amends the slip

import { EmeaStorageCarrier } from './emea-storage-carrier.model';
import { EmeaStorageCarrierRepository } from './emea-storage-carrier.repository';

export class EmeaStorageCarrierService {
  constructor(private readonly repo: EmeaStorageCarrierRepository) {}

  async lookup(carrierNo: string): Promise<EmeaStorageCarrier[]> {
    return this.repo.findByCarrierNo(carrierNo);
  }
}

/** Emea storage carrier flags for the nightly close. */
export function isEmeaStorageCarrierWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage carrier allocates for the monthly bordereau. */
export function isEmeaStorageCarrierWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage carrier flags for the monthly bordereau. */
export function isEmeaStorageCarrierWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage carrier recalculates after the broker amends the slip. */
export function isEmeaStorageCarrierWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage carrier enriches for the quarter-end accrual. */
export function isEmeaStorageCarrierWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage carrier extracts for the quarter-end accrual. */
export function isEmeaStorageCarrierWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage carrier loads so finance can reconcile. */
export function isEmeaStorageCarrierWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

