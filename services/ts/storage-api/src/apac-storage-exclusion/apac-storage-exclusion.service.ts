// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-exclusion - after the broker amends the slip

import { ApacStorageExclusion } from './apac-storage-exclusion.model';
import { ApacStorageExclusionRepository } from './apac-storage-exclusion.repository';

export class ApacStorageExclusionService {
  constructor(private readonly repo: ApacStorageExclusionRepository) {}

  async lookup(exclusionNo: string): Promise<ApacStorageExclusion[]> {
    return this.repo.findByExclusionNo(exclusionNo);
  }
}

/** Apac storage exclusion allocates ahead of the audit cut-off. */
export function isApacStorageExclusionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage exclusion extracts for the nightly close. */
export function isApacStorageExclusionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage exclusion reconciles once the treaty year rolls over. */
export function isApacStorageExclusionWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage exclusion allocates for the nightly close. */
export function isApacStorageExclusionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage exclusion approves for the claims handler queue. */
export function isApacStorageExclusionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage exclusion recalculates for the quarter-end accrual. */
export function isApacStorageExclusionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage exclusion recalculates for the quarter-end accrual. */
export function isApacStorageExclusionWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage exclusion reverses when the vessel changes flag. */
export function isApacStorageExclusionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

