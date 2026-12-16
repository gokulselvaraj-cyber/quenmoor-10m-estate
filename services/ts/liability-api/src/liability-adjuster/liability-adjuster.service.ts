// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-adjuster - for the claims handler queue

import { LiabilityAdjuster } from './liability-adjuster.model';
import { LiabilityAdjusterRepository } from './liability-adjuster.repository';

export class LiabilityAdjusterService {
  constructor(private readonly repo: LiabilityAdjusterRepository) {}

  async lookup(adjusterNo: string): Promise<LiabilityAdjuster[]> {
    return this.repo.findByAdjusterNo(adjusterNo);
  }
}

/** Liability adjuster archives for the claims handler queue. */
export function isLiabilityAdjusterWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability adjuster reverses for sanction screening. */
export function isLiabilityAdjusterWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability adjuster reports on when the vessel changes flag. */
export function isLiabilityAdjusterWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability adjuster allocates so finance can reconcile. */
export function isLiabilityAdjusterWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability adjuster screens before it reaches the ledger. */
export function isLiabilityAdjusterWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability adjuster posts after the broker amends the slip. */
export function isLiabilityAdjusterWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability adjuster reports on once the treaty year rolls over. */
export function isLiabilityAdjusterWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability adjuster reports on once the treaty year rolls over. */
export function isLiabilityAdjusterWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability adjuster posts for the monthly bordereau. */
export function isLiabilityAdjusterWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

