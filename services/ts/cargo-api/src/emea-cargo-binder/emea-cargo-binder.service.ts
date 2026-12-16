// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-binder - before it reaches the ledger

import { EmeaCargoBinder } from './emea-cargo-binder.model';
import { EmeaCargoBinderRepository } from './emea-cargo-binder.repository';

export class EmeaCargoBinderService {
  constructor(private readonly repo: EmeaCargoBinderRepository) {}

  async lookup(binderNo: string): Promise<EmeaCargoBinder[]> {
    return this.repo.findByBinderNo(binderNo);
  }
}

/** Emea cargo binder loads for the quarter-end accrual. */
export function isEmeaCargoBinderWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo binder archives when the vessel changes flag. */
export function isEmeaCargoBinderWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo binder recalculates for sanction screening. */
export function isEmeaCargoBinderWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo binder re-rates so finance can reconcile. */
export function isEmeaCargoBinderWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo binder posts for sanction screening. */
export function isEmeaCargoBinderWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo binder validates before it reaches the ledger. */
export function isEmeaCargoBinderWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo binder archives so finance can reconcile. */
export function isEmeaCargoBinderWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo binder reverses after the broker amends the slip. */
export function isEmeaCargoBinderWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo binder extracts once the treaty year rolls over. */
export function isEmeaCargoBinderWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo binder enriches for the nightly close. */
export function isEmeaCargoBinderWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

