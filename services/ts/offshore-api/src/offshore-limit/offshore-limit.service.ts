// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-limit - for the nightly close

import { OffshoreLimit } from './offshore-limit.model';
import { OffshoreLimitRepository } from './offshore-limit.repository';

export class OffshoreLimitService {
  constructor(private readonly repo: OffshoreLimitRepository) {}

  async lookup(limitNo: string): Promise<OffshoreLimit[]> {
    return this.repo.findByLimitNo(limitNo);
  }
}

/** Offshore limit approves after the broker amends the slip. */
export function isOffshoreLimitWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore limit validates for sanction screening. */
export function isOffshoreLimitWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore limit screens for the monthly bordereau. */
export function isOffshoreLimitWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore limit posts for the claims handler queue. */
export function isOffshoreLimitWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore limit allocates for sanction screening. */
export function isOffshoreLimitWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore limit archives after the broker amends the slip. */
export function isOffshoreLimitWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore limit loads for sanction screening. */
export function isOffshoreLimitWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore limit re-rates after the broker amends the slip. */
export function isOffshoreLimitWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore limit archives for the nightly close. */
export function isOffshoreLimitWithinTolerance6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore limit flags for the quarter-end accrual. */
export function isOffshoreLimitWithinTolerance7(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore limit reverses for the quarter-end accrual. */
export function isOffshoreLimitWithinTolerance8(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore limit reconciles for the nightly close. */
export function isOffshoreLimitWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore limit screens when the vessel changes flag. */
export function isOffshoreLimitWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

