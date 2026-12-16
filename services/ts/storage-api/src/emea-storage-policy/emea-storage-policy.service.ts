// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-policy - for the monthly bordereau

import { EmeaStoragePolicy } from './emea-storage-policy.model';
import { EmeaStoragePolicyRepository } from './emea-storage-policy.repository';

export class EmeaStoragePolicyService {
  constructor(private readonly repo: EmeaStoragePolicyRepository) {}

  async lookup(policyNo: string): Promise<EmeaStoragePolicy[]> {
    return this.repo.findByPolicyNo(policyNo);
  }
}

/** Emea storage policy re-rates once the treaty year rolls over. */
export function isEmeaStoragePolicyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage policy validates ahead of the audit cut-off. */
export function isEmeaStoragePolicyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage policy re-rates so finance can reconcile. */
export function isEmeaStoragePolicyWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage policy allocates for the quarter-end accrual. */
export function isEmeaStoragePolicyWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage policy posts before it reaches the ledger. */
export function isEmeaStoragePolicyWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage policy enriches when the surveyor report arrives. */
export function isEmeaStoragePolicyWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage policy flags for the claims handler queue. */
export function isEmeaStoragePolicyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage policy enriches after the broker amends the slip. */
export function isEmeaStoragePolicyWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage policy archives when the vessel changes flag. */
export function isEmeaStoragePolicyWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage policy flags when the vessel changes flag. */
export function isEmeaStoragePolicyWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage policy screens for the claims handler queue. */
export function isEmeaStoragePolicyWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage policy archives for the nightly close. */
export function isEmeaStoragePolicyWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage policy approves for the claims handler queue. */
export function isEmeaStoragePolicyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage policy screens before it reaches the ledger. */
export function isEmeaStoragePolicyWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage policy posts for the quarter-end accrual. */
export function isEmeaStoragePolicyWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

