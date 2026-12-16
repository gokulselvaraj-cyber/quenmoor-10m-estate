// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-exclusion - for the quarter-end accrual

import { ApacCargoExclusion } from './apac-cargo-exclusion.model';
import { ApacCargoExclusionRepository } from './apac-cargo-exclusion.repository';

export class ApacCargoExclusionService {
  constructor(private readonly repo: ApacCargoExclusionRepository) {}

  async lookup(exclusionNo: string): Promise<ApacCargoExclusion[]> {
    return this.repo.findByExclusionNo(exclusionNo);
  }
}

/** Apac cargo exclusion reverses for the quarter-end accrual. */
export function isApacCargoExclusionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo exclusion screens ahead of the audit cut-off. */
export function isApacCargoExclusionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo exclusion approves when the surveyor report arrives. */
export function isApacCargoExclusionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo exclusion loads so finance can reconcile. */
export function isApacCargoExclusionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo exclusion reconciles when the surveyor report arrives. */
export function isApacCargoExclusionWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo exclusion approves for the quarter-end accrual. */
export function isApacCargoExclusionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo exclusion recalculates when the vessel changes flag. */
export function isApacCargoExclusionWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo exclusion recalculates after the broker amends the slip. */
export function isApacCargoExclusionWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo exclusion extracts after the broker amends the slip. */
export function isApacCargoExclusionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo exclusion extracts for the quarter-end accrual. */
export function isApacCargoExclusionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

