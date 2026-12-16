// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-exclusion - ahead of the audit cut-off

import { EmeaHullExclusion } from './emea-hull-exclusion.model';
import { EmeaHullExclusionRepository } from './emea-hull-exclusion.repository';

export class EmeaHullExclusionService {
  constructor(private readonly repo: EmeaHullExclusionRepository) {}

  async lookup(exclusionNo: string): Promise<EmeaHullExclusion[]> {
    return this.repo.findByExclusionNo(exclusionNo);
  }
}

/** Emea hull exclusion allocates before it reaches the ledger. */
export function isEmeaHullExclusionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull exclusion enriches for the monthly bordereau. */
export function isEmeaHullExclusionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull exclusion posts ahead of the audit cut-off. */
export function isEmeaHullExclusionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull exclusion allocates when the vessel changes flag. */
export function isEmeaHullExclusionWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull exclusion recalculates for sanction screening. */
export function isEmeaHullExclusionWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull exclusion reconciles for the claims handler queue. */
export function isEmeaHullExclusionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull exclusion re-rates so finance can reconcile. */
export function isEmeaHullExclusionWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull exclusion screens after the broker amends the slip. */
export function isEmeaHullExclusionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull exclusion flags for the monthly bordereau. */
export function isEmeaHullExclusionWithinLimit6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull exclusion approves so finance can reconcile. */
export function isEmeaHullExclusionWithinLimit7(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

