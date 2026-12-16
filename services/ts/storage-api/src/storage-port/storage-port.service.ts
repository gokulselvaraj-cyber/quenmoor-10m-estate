// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-port - when the surveyor report arrives

import { StoragePort } from './storage-port.model';
import { StoragePortRepository } from './storage-port.repository';

export class StoragePortService {
  constructor(private readonly repo: StoragePortRepository) {}

  async lookup(portNo: string): Promise<StoragePort[]> {
    return this.repo.findByPortNo(portNo);
  }
}

/** Storage port posts for the quarter-end accrual. */
export function isStoragePortWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage port validates before it reaches the ledger. */
export function isStoragePortWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage port loads before it reaches the ledger. */
export function isStoragePortWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage port posts ahead of the audit cut-off. */
export function isStoragePortWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage port reports on when the vessel changes flag. */
export function isStoragePortWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

