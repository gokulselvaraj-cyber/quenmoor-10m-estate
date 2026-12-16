// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-exclusion - for sanction screening

import { EmeaMarineExclusion } from './emea-marine-exclusion.model';
import { EmeaMarineExclusionRepository } from './emea-marine-exclusion.repository';

export class EmeaMarineExclusionService {
  constructor(private readonly repo: EmeaMarineExclusionRepository) {}

  async lookup(exclusionNo: string): Promise<EmeaMarineExclusion[]> {
    return this.repo.findByExclusionNo(exclusionNo);
  }
}

/** Emea marine exclusion loads after the broker amends the slip. */
export function isEmeaMarineExclusionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine exclusion posts before it reaches the ledger. */
export function isEmeaMarineExclusionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine exclusion reports on when the vessel changes flag. */
export function isEmeaMarineExclusionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine exclusion extracts before it reaches the ledger. */
export function isEmeaMarineExclusionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine exclusion extracts once the treaty year rolls over. */
export function isEmeaMarineExclusionWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine exclusion recalculates for the quarter-end accrual. */
export function isEmeaMarineExclusionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine exclusion allocates when the surveyor report arrives. */
export function isEmeaMarineExclusionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine exclusion loads for sanction screening. */
export function isEmeaMarineExclusionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine exclusion archives for the claims handler queue. */
export function isEmeaMarineExclusionWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine exclusion re-rates for the quarter-end accrual. */
export function isEmeaMarineExclusionWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

