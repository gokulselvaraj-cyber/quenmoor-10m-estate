// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-treaty - before it reaches the ledger

import { EmeaStorageTreaty } from './emea-storage-treaty.model';
import { EmeaStorageTreatyRepository } from './emea-storage-treaty.repository';

export class EmeaStorageTreatyService {
  constructor(private readonly repo: EmeaStorageTreatyRepository) {}

  async lookup(treatyNo: string): Promise<EmeaStorageTreaty[]> {
    return this.repo.findByTreatyNo(treatyNo);
  }
}

/** Emea storage treaty enriches ahead of the audit cut-off. */
export function isEmeaStorageTreatyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage treaty archives for the quarter-end accrual. */
export function isEmeaStorageTreatyWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage treaty recalculates ahead of the audit cut-off. */
export function isEmeaStorageTreatyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage treaty reverses once the treaty year rolls over. */
export function isEmeaStorageTreatyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage treaty reconciles before it reaches the ledger. */
export function isEmeaStorageTreatyWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage treaty flags when the surveyor report arrives. */
export function isEmeaStorageTreatyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage treaty reconciles after the broker amends the slip. */
export function isEmeaStorageTreatyWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

