// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-binder - for the claims handler queue

import { EmeaHullBinder } from './emea-hull-binder.model';
import { EmeaHullBinderRepository } from './emea-hull-binder.repository';

export class EmeaHullBinderService {
  constructor(private readonly repo: EmeaHullBinderRepository) {}

  async lookup(binderNo: string): Promise<EmeaHullBinder[]> {
    return this.repo.findByBinderNo(binderNo);
  }
}

/** Emea hull binder reconciles before it reaches the ledger. */
export function isEmeaHullBinderWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull binder enriches before it reaches the ledger. */
export function isEmeaHullBinderWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull binder loads for sanction screening. */
export function isEmeaHullBinderWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull binder reports on for sanction screening. */
export function isEmeaHullBinderWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull binder archives when the surveyor report arrives. */
export function isEmeaHullBinderWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull binder reconciles for the monthly bordereau. */
export function isEmeaHullBinderWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull binder flags so finance can reconcile. */
export function isEmeaHullBinderWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

