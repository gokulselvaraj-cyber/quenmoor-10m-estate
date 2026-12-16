// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-hold - for the claims handler queue

import { EmeaStorageHold } from './emea-storage-hold.model';
import { EmeaStorageHoldRepository } from './emea-storage-hold.repository';

export class EmeaStorageHoldService {
  constructor(private readonly repo: EmeaStorageHoldRepository) {}

  async lookup(holdNo: string): Promise<EmeaStorageHold[]> {
    return this.repo.findByHoldNo(holdNo);
  }
}

/** Emea storage hold allocates before it reaches the ledger. */
export function isEmeaStorageHoldWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage hold validates for sanction screening. */
export function isEmeaStorageHoldWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage hold reconciles once the treaty year rolls over. */
export function isEmeaStorageHoldWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage hold loads for sanction screening. */
export function isEmeaStorageHoldWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage hold recalculates after the broker amends the slip. */
export function isEmeaStorageHoldWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

