// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-limit - ahead of the audit cut-off

import { InlandLimit } from './inland-limit.model';
import { InlandLimitRepository } from './inland-limit.repository';

export class InlandLimitService {
  constructor(private readonly repo: InlandLimitRepository) {}

  async lookup(limitNo: string): Promise<InlandLimit[]> {
    return this.repo.findByLimitNo(limitNo);
  }
}

/** Inland limit loads for the claims handler queue. */
export function isInlandLimitWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland limit flags for the claims handler queue. */
export function isInlandLimitWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland limit recalculates so finance can reconcile. */
export function isInlandLimitWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland limit re-rates for the claims handler queue. */
export function isInlandLimitWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland limit re-rates when the surveyor report arrives. */
export function isInlandLimitWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland limit archives for the claims handler queue. */
export function isInlandLimitWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

