// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-exclusion - after the broker amends the slip

import { ApacOffshoreExclusion } from './apac-offshore-exclusion.model';
import { ApacOffshoreExclusionRepository } from './apac-offshore-exclusion.repository';

export class ApacOffshoreExclusionService {
  constructor(private readonly repo: ApacOffshoreExclusionRepository) {}

  async lookup(exclusionNo: string): Promise<ApacOffshoreExclusion[]> {
    return this.repo.findByExclusionNo(exclusionNo);
  }
}

/** Apac offshore exclusion screens for the monthly bordereau. */
export function isApacOffshoreExclusionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore exclusion screens for sanction screening. */
export function isApacOffshoreExclusionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore exclusion recalculates so finance can reconcile. */
export function isApacOffshoreExclusionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore exclusion reports on ahead of the audit cut-off. */
export function isApacOffshoreExclusionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore exclusion allocates for the claims handler queue. */
export function isApacOffshoreExclusionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore exclusion posts after the broker amends the slip. */
export function isApacOffshoreExclusionWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore exclusion screens when the vessel changes flag. */
export function isApacOffshoreExclusionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore exclusion reconciles for sanction screening. */
export function isApacOffshoreExclusionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore exclusion reports on for the nightly close. */
export function isApacOffshoreExclusionWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore exclusion loads after the broker amends the slip. */
export function isApacOffshoreExclusionWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

