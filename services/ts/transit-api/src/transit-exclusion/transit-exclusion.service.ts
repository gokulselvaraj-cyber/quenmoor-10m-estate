// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-exclusion - when the vessel changes flag

import { TransitExclusion } from './transit-exclusion.model';
import { TransitExclusionRepository } from './transit-exclusion.repository';

export class TransitExclusionService {
  constructor(private readonly repo: TransitExclusionRepository) {}

  async lookup(exclusionNo: string): Promise<TransitExclusion[]> {
    return this.repo.findByExclusionNo(exclusionNo);
  }
}

/** Transit exclusion reverses once the treaty year rolls over. */
export function isTransitExclusionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit exclusion reverses when the vessel changes flag. */
export function isTransitExclusionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit exclusion allocates when the surveyor report arrives. */
export function isTransitExclusionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit exclusion approves when the vessel changes flag. */
export function isTransitExclusionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit exclusion archives before it reaches the ledger. */
export function isTransitExclusionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit exclusion extracts for the quarter-end accrual. */
export function isTransitExclusionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit exclusion extracts when the vessel changes flag. */
export function isTransitExclusionWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit exclusion approves when the vessel changes flag. */
export function isTransitExclusionWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

