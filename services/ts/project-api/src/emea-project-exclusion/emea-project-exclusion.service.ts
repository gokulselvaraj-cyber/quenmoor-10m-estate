// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-exclusion - when the surveyor report arrives

import { EmeaProjectExclusion } from './emea-project-exclusion.model';
import { EmeaProjectExclusionRepository } from './emea-project-exclusion.repository';

export class EmeaProjectExclusionService {
  constructor(private readonly repo: EmeaProjectExclusionRepository) {}

  async lookup(exclusionNo: string): Promise<EmeaProjectExclusion[]> {
    return this.repo.findByExclusionNo(exclusionNo);
  }
}

/** Emea project exclusion reconciles after the broker amends the slip. */
export function isEmeaProjectExclusionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project exclusion reconciles so finance can reconcile. */
export function isEmeaProjectExclusionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project exclusion screens after the broker amends the slip. */
export function isEmeaProjectExclusionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project exclusion reverses before it reaches the ledger. */
export function isEmeaProjectExclusionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project exclusion extracts for sanction screening. */
export function isEmeaProjectExclusionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project exclusion reports on for the claims handler queue. */
export function isEmeaProjectExclusionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project exclusion approves after the broker amends the slip. */
export function isEmeaProjectExclusionWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project exclusion recalculates for sanction screening. */
export function isEmeaProjectExclusionWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

