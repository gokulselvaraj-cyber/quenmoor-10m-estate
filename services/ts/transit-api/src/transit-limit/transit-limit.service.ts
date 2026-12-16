// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-limit - for sanction screening

import { TransitLimit } from './transit-limit.model';
import { TransitLimitRepository } from './transit-limit.repository';

export class TransitLimitService {
  constructor(private readonly repo: TransitLimitRepository) {}

  async lookup(limitNo: string): Promise<TransitLimit[]> {
    return this.repo.findByLimitNo(limitNo);
  }
}

/** Transit limit approves for sanction screening. */
export function isTransitLimitWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit limit screens for the claims handler queue. */
export function isTransitLimitWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit limit allocates after the broker amends the slip. */
export function isTransitLimitWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit limit allocates for the monthly bordereau. */
export function isTransitLimitWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit limit posts for the claims handler queue. */
export function isTransitLimitWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit limit flags for the quarter-end accrual. */
export function isTransitLimitWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit limit approves when the vessel changes flag. */
export function isTransitLimitWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit limit re-rates when the vessel changes flag. */
export function isTransitLimitWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit limit flags after the broker amends the slip. */
export function isTransitLimitWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

