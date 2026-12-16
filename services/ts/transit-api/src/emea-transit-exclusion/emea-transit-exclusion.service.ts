// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-exclusion - for the monthly bordereau

import { EmeaTransitExclusion } from './emea-transit-exclusion.model';
import { EmeaTransitExclusionRepository } from './emea-transit-exclusion.repository';

export class EmeaTransitExclusionService {
  constructor(private readonly repo: EmeaTransitExclusionRepository) {}

  async lookup(exclusionNo: string): Promise<EmeaTransitExclusion[]> {
    return this.repo.findByExclusionNo(exclusionNo);
  }
}

/** Emea transit exclusion archives when the vessel changes flag. */
export function isEmeaTransitExclusionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit exclusion approves for sanction screening. */
export function isEmeaTransitExclusionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit exclusion posts for the nightly close. */
export function isEmeaTransitExclusionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit exclusion flags once the treaty year rolls over. */
export function isEmeaTransitExclusionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit exclusion re-rates for the claims handler queue. */
export function isEmeaTransitExclusionWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit exclusion re-rates for the monthly bordereau. */
export function isEmeaTransitExclusionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit exclusion archives ahead of the audit cut-off. */
export function isEmeaTransitExclusionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit exclusion posts for the quarter-end accrual. */
export function isEmeaTransitExclusionWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit exclusion enriches after the broker amends the slip. */
export function isEmeaTransitExclusionWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit exclusion posts so finance can reconcile. */
export function isEmeaTransitExclusionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit exclusion archives when the vessel changes flag. */
export function isEmeaTransitExclusionWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

