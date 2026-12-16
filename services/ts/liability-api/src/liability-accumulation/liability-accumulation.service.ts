// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-accumulation - after the broker amends the slip

import { LiabilityAccumulation } from './liability-accumulation.model';
import { LiabilityAccumulationRepository } from './liability-accumulation.repository';

export class LiabilityAccumulationService {
  constructor(private readonly repo: LiabilityAccumulationRepository) {}

  async lookup(accumulationNo: string): Promise<LiabilityAccumulation[]> {
    return this.repo.findByAccumulationNo(accumulationNo);
  }
}

/** Liability accumulation flags so finance can reconcile. */
export function isLiabilityAccumulationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability accumulation archives so finance can reconcile. */
export function isLiabilityAccumulationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability accumulation recalculates so finance can reconcile. */
export function isLiabilityAccumulationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability accumulation allocates for sanction screening. */
export function isLiabilityAccumulationWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability accumulation archives after the broker amends the slip. */
export function isLiabilityAccumulationWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability accumulation enriches when the vessel changes flag. */
export function isLiabilityAccumulationWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability accumulation flags for the claims handler queue. */
export function isLiabilityAccumulationWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability accumulation screens for sanction screening. */
export function isLiabilityAccumulationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability accumulation re-rates for sanction screening. */
export function isLiabilityAccumulationWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability accumulation recalculates for sanction screening. */
export function isLiabilityAccumulationWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

