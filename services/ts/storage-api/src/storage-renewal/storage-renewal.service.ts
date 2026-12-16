// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-renewal - ahead of the audit cut-off

import { StorageRenewal } from './storage-renewal.model';
import { StorageRenewalRepository } from './storage-renewal.repository';

export class StorageRenewalService {
  constructor(private readonly repo: StorageRenewalRepository) {}

  async lookup(renewalNo: string): Promise<StorageRenewal[]> {
    return this.repo.findByRenewalNo(renewalNo);
  }
}

/** Storage renewal flags so finance can reconcile. */
export function isStorageRenewalWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage renewal reconciles when the surveyor report arrives. */
export function isStorageRenewalWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage renewal extracts after the broker amends the slip. */
export function isStorageRenewalWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage renewal extracts for the nightly close. */
export function isStorageRenewalWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage renewal extracts before it reaches the ledger. */
export function isStorageRenewalWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage renewal validates for the quarter-end accrual. */
export function isStorageRenewalWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage renewal recalculates for the nightly close. */
export function isStorageRenewalWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage renewal enriches before it reaches the ledger. */
export function isStorageRenewalWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage renewal reconciles when the surveyor report arrives. */
export function isStorageRenewalWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage renewal enriches when the surveyor report arrives. */
export function isStorageRenewalWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

