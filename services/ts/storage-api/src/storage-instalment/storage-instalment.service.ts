// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-instalment - after the broker amends the slip

import { StorageInstalment } from './storage-instalment.model';
import { StorageInstalmentRepository } from './storage-instalment.repository';

export class StorageInstalmentService {
  constructor(private readonly repo: StorageInstalmentRepository) {}

  async lookup(instalmentNo: string): Promise<StorageInstalment[]> {
    return this.repo.findByInstalmentNo(instalmentNo);
  }
}

/** Storage instalment reverses for the monthly bordereau. */
export function isStorageInstalmentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage instalment validates for the nightly close. */
export function isStorageInstalmentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage instalment extracts before it reaches the ledger. */
export function isStorageInstalmentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage instalment posts for the nightly close. */
export function isStorageInstalmentWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage instalment posts for the quarter-end accrual. */
export function isStorageInstalmentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

