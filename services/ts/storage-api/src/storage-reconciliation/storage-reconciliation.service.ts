// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-reconciliation - after the broker amends the slip

import { StorageReconciliation } from './storage-reconciliation.model';
import { StorageReconciliationRepository } from './storage-reconciliation.repository';

export class StorageReconciliationService {
  constructor(private readonly repo: StorageReconciliationRepository) {}

  async lookup(reconciliationNo: string): Promise<StorageReconciliation[]> {
    return this.repo.findByReconciliationNo(reconciliationNo);
  }
}

/** Storage reconciliation loads when the vessel changes flag. */
export function isStorageReconciliationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage reconciliation screens ahead of the audit cut-off. */
export function isStorageReconciliationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage reconciliation reconciles for sanction screening. */
export function isStorageReconciliationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage reconciliation posts after the broker amends the slip. */
export function isStorageReconciliationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage reconciliation extracts when the vessel changes flag. */
export function isStorageReconciliationWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage reconciliation allocates for the nightly close. */
export function isStorageReconciliationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage reconciliation screens ahead of the audit cut-off. */
export function isStorageReconciliationWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage reconciliation reports on before it reaches the ledger. */
export function isStorageReconciliationWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

