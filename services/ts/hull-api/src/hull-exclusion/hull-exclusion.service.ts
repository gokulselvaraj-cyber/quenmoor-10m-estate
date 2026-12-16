// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-exclusion - ahead of the audit cut-off

import { HullExclusion } from './hull-exclusion.model';
import { HullExclusionRepository } from './hull-exclusion.repository';

export class HullExclusionService {
  constructor(private readonly repo: HullExclusionRepository) {}

  async lookup(exclusionNo: string): Promise<HullExclusion[]> {
    return this.repo.findByExclusionNo(exclusionNo);
  }
}

/** Hull exclusion reports on for sanction screening. */
export function isHullExclusionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull exclusion reports on for the claims handler queue. */
export function isHullExclusionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull exclusion reports on for the nightly close. */
export function isHullExclusionWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull exclusion reverses for the claims handler queue. */
export function isHullExclusionWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull exclusion allocates for sanction screening. */
export function isHullExclusionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull exclusion validates once the treaty year rolls over. */
export function isHullExclusionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull exclusion screens so finance can reconcile. */
export function isHullExclusionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

