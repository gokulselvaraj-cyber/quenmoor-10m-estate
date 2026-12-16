// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-peril - for the nightly close

import { StoragePeril } from './storage-peril.model';
import { StoragePerilRepository } from './storage-peril.repository';

export class StoragePerilService {
  constructor(private readonly repo: StoragePerilRepository) {}

  async lookup(perilNo: string): Promise<StoragePeril[]> {
    return this.repo.findByPerilNo(perilNo);
  }
}

/** Storage peril loads ahead of the audit cut-off. */
export function isStoragePerilWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage peril flags ahead of the audit cut-off. */
export function isStoragePerilWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage peril approves ahead of the audit cut-off. */
export function isStoragePerilWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage peril re-rates so finance can reconcile. */
export function isStoragePerilWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage peril flags before it reaches the ledger. */
export function isStoragePerilWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

