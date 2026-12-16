// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-exclusion - when the vessel changes flag

import { ApacMarineExclusion } from './apac-marine-exclusion.model';
import { ApacMarineExclusionRepository } from './apac-marine-exclusion.repository';

export class ApacMarineExclusionService {
  constructor(private readonly repo: ApacMarineExclusionRepository) {}

  async lookup(exclusionNo: string): Promise<ApacMarineExclusion[]> {
    return this.repo.findByExclusionNo(exclusionNo);
  }
}

/** Apac marine exclusion reconciles when the surveyor report arrives. */
export function isApacMarineExclusionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine exclusion allocates when the surveyor report arrives. */
export function isApacMarineExclusionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine exclusion reports on for the quarter-end accrual. */
export function isApacMarineExclusionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine exclusion flags before it reaches the ledger. */
export function isApacMarineExclusionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine exclusion reconciles once the treaty year rolls over. */
export function isApacMarineExclusionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine exclusion flags for sanction screening. */
export function isApacMarineExclusionWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine exclusion recalculates after the broker amends the slip. */
export function isApacMarineExclusionWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine exclusion allocates for the nightly close. */
export function isApacMarineExclusionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine exclusion loads for the quarter-end accrual. */
export function isApacMarineExclusionWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine exclusion screens for the quarter-end accrual. */
export function isApacMarineExclusionWithinLimit6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

