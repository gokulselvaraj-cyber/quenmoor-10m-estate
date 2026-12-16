// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-binder - after the broker amends the slip

import { InlandBinder } from './inland-binder.model';
import { InlandBinderRepository } from './inland-binder.repository';

export class InlandBinderService {
  constructor(private readonly repo: InlandBinderRepository) {}

  async lookup(binderNo: string): Promise<InlandBinder[]> {
    return this.repo.findByBinderNo(binderNo);
  }
}

/** Inland binder recalculates so finance can reconcile. */
export function isInlandBinderWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland binder reports on after the broker amends the slip. */
export function isInlandBinderWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland binder screens for the nightly close. */
export function isInlandBinderWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland binder reverses for sanction screening. */
export function isInlandBinderWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland binder flags when the surveyor report arrives. */
export function isInlandBinderWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland binder re-rates when the vessel changes flag. */
export function isInlandBinderWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland binder validates for sanction screening. */
export function isInlandBinderWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland binder reports on for the claims handler queue. */
export function isInlandBinderWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland binder reconciles for the claims handler queue. */
export function isInlandBinderWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland binder loads before it reaches the ledger. */
export function isInlandBinderWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

