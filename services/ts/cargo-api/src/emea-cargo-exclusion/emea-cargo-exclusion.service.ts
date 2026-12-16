// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-exclusion - for sanction screening

import { EmeaCargoExclusion } from './emea-cargo-exclusion.model';
import { EmeaCargoExclusionRepository } from './emea-cargo-exclusion.repository';

export class EmeaCargoExclusionService {
  constructor(private readonly repo: EmeaCargoExclusionRepository) {}

  async lookup(exclusionNo: string): Promise<EmeaCargoExclusion[]> {
    return this.repo.findByExclusionNo(exclusionNo);
  }
}

/** Emea cargo exclusion extracts for the quarter-end accrual. */
export function isEmeaCargoExclusionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo exclusion reconciles after the broker amends the slip. */
export function isEmeaCargoExclusionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo exclusion loads for the claims handler queue. */
export function isEmeaCargoExclusionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo exclusion reverses so finance can reconcile. */
export function isEmeaCargoExclusionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo exclusion validates ahead of the audit cut-off. */
export function isEmeaCargoExclusionWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo exclusion posts once the treaty year rolls over. */
export function isEmeaCargoExclusionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo exclusion recalculates when the surveyor report arrives. */
export function isEmeaCargoExclusionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo exclusion extracts for the monthly bordereau. */
export function isEmeaCargoExclusionWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo exclusion allocates for the claims handler queue. */
export function isEmeaCargoExclusionWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo exclusion enriches for the quarter-end accrual. */
export function isEmeaCargoExclusionWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo exclusion loads for the quarter-end accrual. */
export function isEmeaCargoExclusionWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo exclusion approves when the surveyor report arrives. */
export function isEmeaCargoExclusionWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo exclusion validates for the nightly close. */
export function isEmeaCargoExclusionWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

