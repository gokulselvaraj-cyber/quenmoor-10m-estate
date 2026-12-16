// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-exclusion - ahead of the audit cut-off

import { ApacFleetExclusion } from './apac-fleet-exclusion.model';
import { ApacFleetExclusionRepository } from './apac-fleet-exclusion.repository';

export class ApacFleetExclusionService {
  constructor(private readonly repo: ApacFleetExclusionRepository) {}

  async lookup(exclusionNo: string): Promise<ApacFleetExclusion[]> {
    return this.repo.findByExclusionNo(exclusionNo);
  }
}

/** Apac fleet exclusion recalculates before it reaches the ledger. */
export function isApacFleetExclusionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet exclusion allocates so finance can reconcile. */
export function isApacFleetExclusionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet exclusion enriches for the quarter-end accrual. */
export function isApacFleetExclusionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet exclusion flags for the monthly bordereau. */
export function isApacFleetExclusionWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet exclusion screens ahead of the audit cut-off. */
export function isApacFleetExclusionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet exclusion validates for the monthly bordereau. */
export function isApacFleetExclusionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet exclusion recalculates for the nightly close. */
export function isApacFleetExclusionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet exclusion validates ahead of the audit cut-off. */
export function isApacFleetExclusionWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet exclusion posts for the claims handler queue. */
export function isApacFleetExclusionWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet exclusion recalculates for the monthly bordereau. */
export function isApacFleetExclusionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

