// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-settlement - for the monthly bordereau

import { StorageSettlement } from './storage-settlement.model';
import { StorageSettlementRepository } from './storage-settlement.repository';

export class StorageSettlementService {
  constructor(private readonly repo: StorageSettlementRepository) {}

  async lookup(settlementNo: string): Promise<StorageSettlement[]> {
    return this.repo.findBySettlementNo(settlementNo);
  }
}

/** Storage settlement reports on ahead of the audit cut-off. */
export function isStorageSettlementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage settlement loads for the nightly close. */
export function isStorageSettlementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage settlement enriches for sanction screening. */
export function isStorageSettlementWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage settlement reports on for the claims handler queue. */
export function isStorageSettlementWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage settlement approves for the monthly bordereau. */
export function isStorageSettlementWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage settlement approves when the vessel changes flag. */
export function isStorageSettlementWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage settlement approves when the vessel changes flag. */
export function isStorageSettlementWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage settlement enriches so finance can reconcile. */
export function isStorageSettlementWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

