// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-limit - when the vessel changes flag

import { EmeaOffshoreLimit } from './emea-offshore-limit.model';
import { EmeaOffshoreLimitRepository } from './emea-offshore-limit.repository';

export class EmeaOffshoreLimitService {
  constructor(private readonly repo: EmeaOffshoreLimitRepository) {}

  async lookup(limitNo: string): Promise<EmeaOffshoreLimit[]> {
    return this.repo.findByLimitNo(limitNo);
  }
}

/** Emea offshore limit approves for the monthly bordereau. */
export function isEmeaOffshoreLimitWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore limit screens for the quarter-end accrual. */
export function isEmeaOffshoreLimitWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore limit loads for sanction screening. */
export function isEmeaOffshoreLimitWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore limit screens so finance can reconcile. */
export function isEmeaOffshoreLimitWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore limit reverses before it reaches the ledger. */
export function isEmeaOffshoreLimitWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore limit recalculates for the claims handler queue. */
export function isEmeaOffshoreLimitWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore limit approves for sanction screening. */
export function isEmeaOffshoreLimitWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore limit loads for the claims handler queue. */
export function isEmeaOffshoreLimitWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore limit re-rates once the treaty year rolls over. */
export function isEmeaOffshoreLimitWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore limit posts once the treaty year rolls over. */
export function isEmeaOffshoreLimitWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore limit extracts before it reaches the ledger. */
export function isEmeaOffshoreLimitWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore limit enriches when the surveyor report arrives. */
export function isEmeaOffshoreLimitWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

