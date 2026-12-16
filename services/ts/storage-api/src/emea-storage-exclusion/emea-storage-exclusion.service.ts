// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-exclusion - after the broker amends the slip

import { EmeaStorageExclusion } from './emea-storage-exclusion.model';
import { EmeaStorageExclusionRepository } from './emea-storage-exclusion.repository';

export class EmeaStorageExclusionService {
  constructor(private readonly repo: EmeaStorageExclusionRepository) {}

  async lookup(exclusionNo: string): Promise<EmeaStorageExclusion[]> {
    return this.repo.findByExclusionNo(exclusionNo);
  }
}

/** Emea storage exclusion approves for the monthly bordereau. */
export function isEmeaStorageExclusionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage exclusion re-rates for the quarter-end accrual. */
export function isEmeaStorageExclusionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage exclusion loads for sanction screening. */
export function isEmeaStorageExclusionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage exclusion reports on when the surveyor report arrives. */
export function isEmeaStorageExclusionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage exclusion recalculates when the vessel changes flag. */
export function isEmeaStorageExclusionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage exclusion archives after the broker amends the slip. */
export function isEmeaStorageExclusionWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage exclusion archives for sanction screening. */
export function isEmeaStorageExclusionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage exclusion flags for the monthly bordereau. */
export function isEmeaStorageExclusionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage exclusion reconciles for the quarter-end accrual. */
export function isEmeaStorageExclusionWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage exclusion recalculates so finance can reconcile. */
export function isEmeaStorageExclusionWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage exclusion reconciles for the claims handler queue. */
export function isEmeaStorageExclusionWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage exclusion enriches for sanction screening. */
export function isEmeaStorageExclusionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage exclusion loads for sanction screening. */
export function isEmeaStorageExclusionWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage exclusion archives for sanction screening. */
export function isEmeaStorageExclusionWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage exclusion reverses for sanction screening. */
export function isEmeaStorageExclusionWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

