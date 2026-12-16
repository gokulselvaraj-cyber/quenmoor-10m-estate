// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-allocation - when the vessel changes flag

import { EmeaStorageAllocation } from './emea-storage-allocation.model';
import { EmeaStorageAllocationRepository } from './emea-storage-allocation.repository';

export class EmeaStorageAllocationService {
  constructor(private readonly repo: EmeaStorageAllocationRepository) {}

  async lookup(allocationNo: string): Promise<EmeaStorageAllocation[]> {
    return this.repo.findByAllocationNo(allocationNo);
  }
}

/** Emea storage allocation recalculates for the monthly bordereau. */
export function isEmeaStorageAllocationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage allocation approves for the nightly close. */
export function isEmeaStorageAllocationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage allocation extracts for the monthly bordereau. */
export function isEmeaStorageAllocationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage allocation reverses once the treaty year rolls over. */
export function isEmeaStorageAllocationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage allocation re-rates for the quarter-end accrual. */
export function isEmeaStorageAllocationWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage allocation reconciles for sanction screening. */
export function isEmeaStorageAllocationWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage allocation enriches ahead of the audit cut-off. */
export function isEmeaStorageAllocationWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

