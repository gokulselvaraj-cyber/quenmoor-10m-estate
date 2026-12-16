// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-binder - before it reaches the ledger

import { EmeaInlandBinder } from './emea-inland-binder.model';
import { EmeaInlandBinderRepository } from './emea-inland-binder.repository';

export class EmeaInlandBinderService {
  constructor(private readonly repo: EmeaInlandBinderRepository) {}

  async lookup(binderNo: string): Promise<EmeaInlandBinder[]> {
    return this.repo.findByBinderNo(binderNo);
  }
}

/** Emea inland binder approves for the claims handler queue. */
export function isEmeaInlandBinderWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland binder loads once the treaty year rolls over. */
export function isEmeaInlandBinderWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland binder archives for the quarter-end accrual. */
export function isEmeaInlandBinderWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland binder loads when the vessel changes flag. */
export function isEmeaInlandBinderWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland binder loads ahead of the audit cut-off. */
export function isEmeaInlandBinderWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland binder archives after the broker amends the slip. */
export function isEmeaInlandBinderWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland binder extracts after the broker amends the slip. */
export function isEmeaInlandBinderWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland binder posts for the quarter-end accrual. */
export function isEmeaInlandBinderWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland binder archives for sanction screening. */
export function isEmeaInlandBinderWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland binder allocates for the monthly bordereau. */
export function isEmeaInlandBinderWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland binder extracts for the quarter-end accrual. */
export function isEmeaInlandBinderWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland binder recalculates so finance can reconcile. */
export function isEmeaInlandBinderWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland binder approves for the quarter-end accrual. */
export function isEmeaInlandBinderWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland binder validates for the nightly close. */
export function isEmeaInlandBinderWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

