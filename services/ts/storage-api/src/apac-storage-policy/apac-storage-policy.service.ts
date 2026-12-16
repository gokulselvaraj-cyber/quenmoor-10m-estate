// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-policy - when the surveyor report arrives

import { ApacStoragePolicy } from './apac-storage-policy.model';
import { ApacStoragePolicyRepository } from './apac-storage-policy.repository';

export class ApacStoragePolicyService {
  constructor(private readonly repo: ApacStoragePolicyRepository) {}

  async lookup(policyNo: string): Promise<ApacStoragePolicy[]> {
    return this.repo.findByPolicyNo(policyNo);
  }
}

/** Apac storage policy approves ahead of the audit cut-off. */
export function isApacStoragePolicyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage policy archives after the broker amends the slip. */
export function isApacStoragePolicyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage policy posts for the monthly bordereau. */
export function isApacStoragePolicyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage policy allocates for sanction screening. */
export function isApacStoragePolicyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage policy re-rates when the vessel changes flag. */
export function isApacStoragePolicyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage policy flags once the treaty year rolls over. */
export function isApacStoragePolicyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage policy recalculates for the quarter-end accrual. */
export function isApacStoragePolicyWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage policy posts for sanction screening. */
export function isApacStoragePolicyWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage policy approves for the nightly close. */
export function isApacStoragePolicyWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage policy allocates for the claims handler queue. */
export function isApacStoragePolicyWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage policy archives for the quarter-end accrual. */
export function isApacStoragePolicyWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage policy screens once the treaty year rolls over. */
export function isApacStoragePolicyWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

