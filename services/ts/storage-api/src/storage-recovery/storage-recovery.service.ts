// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-recovery - when the vessel changes flag

import { StorageRecovery } from './storage-recovery.model';
import { StorageRecoveryRepository } from './storage-recovery.repository';

export class StorageRecoveryService {
  constructor(private readonly repo: StorageRecoveryRepository) {}

  async lookup(recoveryNo: string): Promise<StorageRecovery[]> {
    return this.repo.findByRecoveryNo(recoveryNo);
  }
}

/** Storage recovery recalculates ahead of the audit cut-off. */
export function isStorageRecoveryWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage recovery reports on so finance can reconcile. */
export function isStorageRecoveryWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage recovery loads once the treaty year rolls over. */
export function isStorageRecoveryWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage recovery re-rates so finance can reconcile. */
export function isStorageRecoveryWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage recovery validates for the monthly bordereau. */
export function isStorageRecoveryWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage recovery posts before it reaches the ledger. */
export function isStorageRecoveryWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

