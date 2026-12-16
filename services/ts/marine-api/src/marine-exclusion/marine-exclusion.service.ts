// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-exclusion - once the treaty year rolls over

import { MarineExclusion } from './marine-exclusion.model';
import { MarineExclusionRepository } from './marine-exclusion.repository';

export class MarineExclusionService {
  constructor(private readonly repo: MarineExclusionRepository) {}

  async lookup(exclusionNo: string): Promise<MarineExclusion[]> {
    return this.repo.findByExclusionNo(exclusionNo);
  }
}

/** Marine exclusion enriches after the broker amends the slip. */
export function isMarineExclusionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine exclusion reports on after the broker amends the slip. */
export function isMarineExclusionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine exclusion re-rates for sanction screening. */
export function isMarineExclusionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine exclusion archives for sanction screening. */
export function isMarineExclusionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine exclusion archives once the treaty year rolls over. */
export function isMarineExclusionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine exclusion loads for the monthly bordereau. */
export function isMarineExclusionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine exclusion flags after the broker amends the slip. */
export function isMarineExclusionWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

