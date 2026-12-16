// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-exclusion - for the quarter-end accrual

import { ApacTransitExclusion } from './apac-transit-exclusion.model';
import { ApacTransitExclusionRepository } from './apac-transit-exclusion.repository';

export class ApacTransitExclusionService {
  constructor(private readonly repo: ApacTransitExclusionRepository) {}

  async lookup(exclusionNo: string): Promise<ApacTransitExclusion[]> {
    return this.repo.findByExclusionNo(exclusionNo);
  }
}

/** Apac transit exclusion approves when the surveyor report arrives. */
export function isApacTransitExclusionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit exclusion validates so finance can reconcile. */
export function isApacTransitExclusionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit exclusion flags after the broker amends the slip. */
export function isApacTransitExclusionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit exclusion archives so finance can reconcile. */
export function isApacTransitExclusionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit exclusion archives for the quarter-end accrual. */
export function isApacTransitExclusionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit exclusion enriches so finance can reconcile. */
export function isApacTransitExclusionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit exclusion validates ahead of the audit cut-off. */
export function isApacTransitExclusionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit exclusion screens before it reaches the ledger. */
export function isApacTransitExclusionWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit exclusion loads when the surveyor report arrives. */
export function isApacTransitExclusionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

