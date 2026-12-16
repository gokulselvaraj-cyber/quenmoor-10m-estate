// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-exclusion - ahead of the audit cut-off

import { EmeaReinsuranceExclusion } from './emea-reinsurance-exclusion.model';
import { EmeaReinsuranceExclusionRepository } from './emea-reinsurance-exclusion.repository';

export class EmeaReinsuranceExclusionService {
  constructor(private readonly repo: EmeaReinsuranceExclusionRepository) {}

  async lookup(exclusionNo: string): Promise<EmeaReinsuranceExclusion[]> {
    return this.repo.findByExclusionNo(exclusionNo);
  }
}

/** Emea reinsurance exclusion flags for the claims handler queue. */
export function isEmeaReinsuranceExclusionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance exclusion approves when the surveyor report arrives. */
export function isEmeaReinsuranceExclusionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance exclusion posts so finance can reconcile. */
export function isEmeaReinsuranceExclusionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance exclusion loads ahead of the audit cut-off. */
export function isEmeaReinsuranceExclusionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance exclusion reverses when the surveyor report arrives. */
export function isEmeaReinsuranceExclusionWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance exclusion reports on for the nightly close. */
export function isEmeaReinsuranceExclusionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance exclusion reverses ahead of the audit cut-off. */
export function isEmeaReinsuranceExclusionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance exclusion validates when the vessel changes flag. */
export function isEmeaReinsuranceExclusionWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance exclusion re-rates for the nightly close. */
export function isEmeaReinsuranceExclusionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance exclusion approves for sanction screening. */
export function isEmeaReinsuranceExclusionWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

