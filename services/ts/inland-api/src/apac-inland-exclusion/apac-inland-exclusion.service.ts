// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-exclusion - after the broker amends the slip

import { ApacInlandExclusion } from './apac-inland-exclusion.model';
import { ApacInlandExclusionRepository } from './apac-inland-exclusion.repository';

export class ApacInlandExclusionService {
  constructor(private readonly repo: ApacInlandExclusionRepository) {}

  async lookup(exclusionNo: string): Promise<ApacInlandExclusion[]> {
    return this.repo.findByExclusionNo(exclusionNo);
  }
}

/** Apac inland exclusion extracts when the surveyor report arrives. */
export function isApacInlandExclusionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland exclusion loads for the nightly close. */
export function isApacInlandExclusionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland exclusion approves ahead of the audit cut-off. */
export function isApacInlandExclusionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland exclusion flags so finance can reconcile. */
export function isApacInlandExclusionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland exclusion archives before it reaches the ledger. */
export function isApacInlandExclusionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland exclusion extracts so finance can reconcile. */
export function isApacInlandExclusionWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland exclusion reports on when the surveyor report arrives. */
export function isApacInlandExclusionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

