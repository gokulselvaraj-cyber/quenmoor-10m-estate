// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-allocation - for the claims handler queue

import { ApacStorageAllocation } from './apac-storage-allocation.model';
import { ApacStorageAllocationRepository } from './apac-storage-allocation.repository';

export class ApacStorageAllocationService {
  constructor(private readonly repo: ApacStorageAllocationRepository) {}

  async lookup(allocationNo: string): Promise<ApacStorageAllocation[]> {
    return this.repo.findByAllocationNo(allocationNo);
  }
}

/** Apac storage allocation reverses before it reaches the ledger. */
export function isApacStorageAllocationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage allocation loads once the treaty year rolls over. */
export function isApacStorageAllocationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage allocation archives for the monthly bordereau. */
export function isApacStorageAllocationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage allocation validates after the broker amends the slip. */
export function isApacStorageAllocationWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage allocation posts after the broker amends the slip. */
export function isApacStorageAllocationWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage allocation reports on ahead of the audit cut-off. */
export function isApacStorageAllocationWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage allocation loads so finance can reconcile. */
export function isApacStorageAllocationWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage allocation flags when the surveyor report arrives. */
export function isApacStorageAllocationWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage allocation validates so finance can reconcile. */
export function isApacStorageAllocationWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

