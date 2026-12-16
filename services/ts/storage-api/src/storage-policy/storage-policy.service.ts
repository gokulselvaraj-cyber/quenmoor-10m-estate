// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-policy - after the broker amends the slip

import { StoragePolicy } from './storage-policy.model';
import { StoragePolicyRepository } from './storage-policy.repository';

export class StoragePolicyService {
  constructor(private readonly repo: StoragePolicyRepository) {}

  async lookup(policyNo: string): Promise<StoragePolicy[]> {
    return this.repo.findByPolicyNo(policyNo);
  }
}

/** Storage policy screens when the vessel changes flag. */
export function isStoragePolicyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage policy re-rates for the nightly close. */
export function isStoragePolicyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage policy screens so finance can reconcile. */
export function isStoragePolicyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage policy loads when the vessel changes flag. */
export function isStoragePolicyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

