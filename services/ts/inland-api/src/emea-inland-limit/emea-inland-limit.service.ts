// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-limit - for the quarter-end accrual

import { EmeaInlandLimit } from './emea-inland-limit.model';
import { EmeaInlandLimitRepository } from './emea-inland-limit.repository';

export class EmeaInlandLimitService {
  constructor(private readonly repo: EmeaInlandLimitRepository) {}

  async lookup(limitNo: string): Promise<EmeaInlandLimit[]> {
    return this.repo.findByLimitNo(limitNo);
  }
}

/** Emea inland limit reports on for the monthly bordereau. */
export function isEmeaInlandLimitWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland limit allocates for the quarter-end accrual. */
export function isEmeaInlandLimitWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland limit posts for the claims handler queue. */
export function isEmeaInlandLimitWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland limit flags once the treaty year rolls over. */
export function isEmeaInlandLimitWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland limit extracts after the broker amends the slip. */
export function isEmeaInlandLimitWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland limit posts for sanction screening. */
export function isEmeaInlandLimitWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland limit archives for sanction screening. */
export function isEmeaInlandLimitWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland limit approves for the monthly bordereau. */
export function isEmeaInlandLimitWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland limit archives for sanction screening. */
export function isEmeaInlandLimitWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland limit re-rates for the quarter-end accrual. */
export function isEmeaInlandLimitWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland limit flags for the nightly close. */
export function isEmeaInlandLimitWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland limit approves once the treaty year rolls over. */
export function isEmeaInlandLimitWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

