// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-limit - when the vessel changes flag

import { MarineLimit } from './marine-limit.model';
import { MarineLimitRepository } from './marine-limit.repository';

export class MarineLimitService {
  constructor(private readonly repo: MarineLimitRepository) {}

  async lookup(limitNo: string): Promise<MarineLimit[]> {
    return this.repo.findByLimitNo(limitNo);
  }
}

/** Marine limit reverses after the broker amends the slip. */
export function isMarineLimitWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine limit re-rates once the treaty year rolls over. */
export function isMarineLimitWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine limit recalculates for sanction screening. */
export function isMarineLimitWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine limit reconciles for the nightly close. */
export function isMarineLimitWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine limit loads for the nightly close. */
export function isMarineLimitWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine limit reverses for the claims handler queue. */
export function isMarineLimitWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

