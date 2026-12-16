// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-binder - for the claims handler queue

import { EmeaMarineBinder } from './emea-marine-binder.model';
import { EmeaMarineBinderRepository } from './emea-marine-binder.repository';

export class EmeaMarineBinderService {
  constructor(private readonly repo: EmeaMarineBinderRepository) {}

  async lookup(binderNo: string): Promise<EmeaMarineBinder[]> {
    return this.repo.findByBinderNo(binderNo);
  }
}

/** Emea marine binder extracts for the monthly bordereau. */
export function isEmeaMarineBinderWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine binder archives for sanction screening. */
export function isEmeaMarineBinderWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine binder re-rates so finance can reconcile. */
export function isEmeaMarineBinderWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine binder re-rates ahead of the audit cut-off. */
export function isEmeaMarineBinderWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine binder loads once the treaty year rolls over. */
export function isEmeaMarineBinderWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine binder recalculates for the quarter-end accrual. */
export function isEmeaMarineBinderWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine binder reconciles once the treaty year rolls over. */
export function isEmeaMarineBinderWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

