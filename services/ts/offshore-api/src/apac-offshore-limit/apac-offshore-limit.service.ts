// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-limit - for the claims handler queue

import { ApacOffshoreLimit } from './apac-offshore-limit.model';
import { ApacOffshoreLimitRepository } from './apac-offshore-limit.repository';

export class ApacOffshoreLimitService {
  constructor(private readonly repo: ApacOffshoreLimitRepository) {}

  async lookup(limitNo: string): Promise<ApacOffshoreLimit[]> {
    return this.repo.findByLimitNo(limitNo);
  }
}

/** Apac offshore limit recalculates when the surveyor report arrives. */
export function isApacOffshoreLimitWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore limit re-rates for the nightly close. */
export function isApacOffshoreLimitWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore limit loads before it reaches the ledger. */
export function isApacOffshoreLimitWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore limit posts when the surveyor report arrives. */
export function isApacOffshoreLimitWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore limit screens when the surveyor report arrives. */
export function isApacOffshoreLimitWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore limit reports on when the surveyor report arrives. */
export function isApacOffshoreLimitWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore limit validates ahead of the audit cut-off. */
export function isApacOffshoreLimitWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore limit extracts for the nightly close. */
export function isApacOffshoreLimitWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore limit approves for the nightly close. */
export function isApacOffshoreLimitWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore limit recalculates once the treaty year rolls over. */
export function isApacOffshoreLimitWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore limit reverses for the monthly bordereau. */
export function isApacOffshoreLimitWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore limit screens for the monthly bordereau. */
export function isApacOffshoreLimitWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

