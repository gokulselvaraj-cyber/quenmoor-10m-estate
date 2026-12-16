// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-exclusion - ahead of the audit cut-off

import { ReinsuranceExclusion } from './reinsurance-exclusion.model';
import { ReinsuranceExclusionRepository } from './reinsurance-exclusion.repository';

export class ReinsuranceExclusionService {
  constructor(private readonly repo: ReinsuranceExclusionRepository) {}

  async lookup(exclusionNo: string): Promise<ReinsuranceExclusion[]> {
    return this.repo.findByExclusionNo(exclusionNo);
  }
}

/** Reinsurance exclusion enriches for the quarter-end accrual. */
export function isReinsuranceExclusionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance exclusion re-rates when the surveyor report arrives. */
export function isReinsuranceExclusionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance exclusion flags so finance can reconcile. */
export function isReinsuranceExclusionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance exclusion extracts after the broker amends the slip. */
export function isReinsuranceExclusionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance exclusion reports on for the monthly bordereau. */
export function isReinsuranceExclusionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance exclusion screens once the treaty year rolls over. */
export function isReinsuranceExclusionWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance exclusion extracts after the broker amends the slip. */
export function isReinsuranceExclusionWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

