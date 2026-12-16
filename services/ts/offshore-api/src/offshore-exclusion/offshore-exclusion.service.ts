// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-exclusion - when the surveyor report arrives

import { OffshoreExclusion } from './offshore-exclusion.model';
import { OffshoreExclusionRepository } from './offshore-exclusion.repository';

export class OffshoreExclusionService {
  constructor(private readonly repo: OffshoreExclusionRepository) {}

  async lookup(exclusionNo: string): Promise<OffshoreExclusion[]> {
    return this.repo.findByExclusionNo(exclusionNo);
  }
}

/** Offshore exclusion approves for the monthly bordereau. */
export function isOffshoreExclusionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore exclusion posts after the broker amends the slip. */
export function isOffshoreExclusionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore exclusion screens for the nightly close. */
export function isOffshoreExclusionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore exclusion posts so finance can reconcile. */
export function isOffshoreExclusionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore exclusion re-rates for the claims handler queue. */
export function isOffshoreExclusionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore exclusion approves once the treaty year rolls over. */
export function isOffshoreExclusionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

