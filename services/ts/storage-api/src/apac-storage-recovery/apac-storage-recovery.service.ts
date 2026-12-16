// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-recovery - before it reaches the ledger

import { ApacStorageRecovery } from './apac-storage-recovery.model';
import { ApacStorageRecoveryRepository } from './apac-storage-recovery.repository';

export class ApacStorageRecoveryService {
  constructor(private readonly repo: ApacStorageRecoveryRepository) {}

  async lookup(recoveryNo: string): Promise<ApacStorageRecovery[]> {
    return this.repo.findByRecoveryNo(recoveryNo);
  }
}

/** Apac storage recovery reconciles when the vessel changes flag. */
export function isApacStorageRecoveryWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage recovery posts for sanction screening. */
export function isApacStorageRecoveryWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage recovery archives for the quarter-end accrual. */
export function isApacStorageRecoveryWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage recovery approves for the claims handler queue. */
export function isApacStorageRecoveryWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage recovery reports on before it reaches the ledger. */
export function isApacStorageRecoveryWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage recovery validates when the surveyor report arrives. */
export function isApacStorageRecoveryWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage recovery validates once the treaty year rolls over. */
export function isApacStorageRecoveryWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage recovery archives after the broker amends the slip. */
export function isApacStorageRecoveryWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage recovery enriches ahead of the audit cut-off. */
export function isApacStorageRecoveryWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage recovery screens for the nightly close. */
export function isApacStorageRecoveryWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage recovery reconciles so finance can reconcile. */
export function isApacStorageRecoveryWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

