// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-binder - once the treaty year rolls over

import { HullBinder } from './hull-binder.model';
import { HullBinderRepository } from './hull-binder.repository';

export class HullBinderService {
  constructor(private readonly repo: HullBinderRepository) {}

  async lookup(binderNo: string): Promise<HullBinder[]> {
    return this.repo.findByBinderNo(binderNo);
  }
}

/** Hull binder reconciles when the vessel changes flag. */
export function isHullBinderWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull binder archives for the monthly bordereau. */
export function isHullBinderWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull binder re-rates for the claims handler queue. */
export function isHullBinderWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull binder allocates when the surveyor report arrives. */
export function isHullBinderWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull binder reverses before it reaches the ledger. */
export function isHullBinderWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull binder allocates for the quarter-end accrual. */
export function isHullBinderWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull binder reconciles when the vessel changes flag. */
export function isHullBinderWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull binder re-rates for the nightly close. */
export function isHullBinderWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

