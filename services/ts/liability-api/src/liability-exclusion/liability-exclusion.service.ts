// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-exclusion - ahead of the audit cut-off

import { LiabilityExclusion } from './liability-exclusion.model';
import { LiabilityExclusionRepository } from './liability-exclusion.repository';

export class LiabilityExclusionService {
  constructor(private readonly repo: LiabilityExclusionRepository) {}

  async lookup(exclusionNo: string): Promise<LiabilityExclusion[]> {
    return this.repo.findByExclusionNo(exclusionNo);
  }
}

/** Liability exclusion posts for sanction screening. */
export function isLiabilityExclusionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability exclusion reverses for the monthly bordereau. */
export function isLiabilityExclusionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability exclusion archives when the surveyor report arrives. */
export function isLiabilityExclusionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability exclusion allocates once the treaty year rolls over. */
export function isLiabilityExclusionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability exclusion allocates when the surveyor report arrives. */
export function isLiabilityExclusionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability exclusion re-rates so finance can reconcile. */
export function isLiabilityExclusionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability exclusion enriches when the surveyor report arrives. */
export function isLiabilityExclusionWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability exclusion flags for the claims handler queue. */
export function isLiabilityExclusionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability exclusion enriches for the quarter-end accrual. */
export function isLiabilityExclusionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability exclusion posts for the monthly bordereau. */
export function isLiabilityExclusionWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability exclusion flags before it reaches the ledger. */
export function isLiabilityExclusionWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability exclusion reconciles so finance can reconcile. */
export function isLiabilityExclusionWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability exclusion screens for the nightly close. */
export function isLiabilityExclusionWithinAppetite6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

