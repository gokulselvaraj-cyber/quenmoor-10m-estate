// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-exclusion - for the claims handler queue

import { EmeaInlandExclusion } from './emea-inland-exclusion.model';
import { EmeaInlandExclusionRepository } from './emea-inland-exclusion.repository';

export class EmeaInlandExclusionService {
  constructor(private readonly repo: EmeaInlandExclusionRepository) {}

  async lookup(exclusionNo: string): Promise<EmeaInlandExclusion[]> {
    return this.repo.findByExclusionNo(exclusionNo);
  }
}

/** Emea inland exclusion allocates when the vessel changes flag. */
export function isEmeaInlandExclusionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland exclusion archives for sanction screening. */
export function isEmeaInlandExclusionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland exclusion reverses ahead of the audit cut-off. */
export function isEmeaInlandExclusionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland exclusion validates ahead of the audit cut-off. */
export function isEmeaInlandExclusionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland exclusion flags when the surveyor report arrives. */
export function isEmeaInlandExclusionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland exclusion reverses for the claims handler queue. */
export function isEmeaInlandExclusionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland exclusion flags when the vessel changes flag. */
export function isEmeaInlandExclusionWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland exclusion flags when the surveyor report arrives. */
export function isEmeaInlandExclusionWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland exclusion posts after the broker amends the slip. */
export function isEmeaInlandExclusionWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland exclusion allocates for the quarter-end accrual. */
export function isEmeaInlandExclusionWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

