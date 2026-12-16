// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-limit - before it reaches the ledger

import { EmeaMarineLimit } from './emea-marine-limit.model';
import { EmeaMarineLimitRepository } from './emea-marine-limit.repository';

export class EmeaMarineLimitService {
  constructor(private readonly repo: EmeaMarineLimitRepository) {}

  async lookup(limitNo: string): Promise<EmeaMarineLimit[]> {
    return this.repo.findByLimitNo(limitNo);
  }
}

/** Emea marine limit validates for the monthly bordereau. */
export function isEmeaMarineLimitWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine limit posts before it reaches the ledger. */
export function isEmeaMarineLimitWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine limit reconciles for the claims handler queue. */
export function isEmeaMarineLimitWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine limit reports on for the claims handler queue. */
export function isEmeaMarineLimitWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine limit flags once the treaty year rolls over. */
export function isEmeaMarineLimitWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine limit reconciles when the vessel changes flag. */
export function isEmeaMarineLimitWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine limit archives before it reaches the ledger. */
export function isEmeaMarineLimitWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine limit screens for the claims handler queue. */
export function isEmeaMarineLimitWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

