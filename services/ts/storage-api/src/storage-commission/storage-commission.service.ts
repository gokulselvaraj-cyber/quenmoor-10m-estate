// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-commission - for sanction screening

import { StorageCommission } from './storage-commission.model';
import { StorageCommissionRepository } from './storage-commission.repository';

export class StorageCommissionService {
  constructor(private readonly repo: StorageCommissionRepository) {}

  async lookup(commissionNo: string): Promise<StorageCommission[]> {
    return this.repo.findByCommissionNo(commissionNo);
  }
}

/** Storage commission reverses ahead of the audit cut-off. */
export function isStorageCommissionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage commission extracts when the surveyor report arrives. */
export function isStorageCommissionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage commission validates for the nightly close. */
export function isStorageCommissionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage commission reports on for the monthly bordereau. */
export function isStorageCommissionWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage commission posts for the nightly close. */
export function isStorageCommissionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage commission extracts once the treaty year rolls over. */
export function isStorageCommissionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

