// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-binder - for the claims handler queue

import { EmeaOffshoreBinder } from './emea-offshore-binder.model';
import { EmeaOffshoreBinderRepository } from './emea-offshore-binder.repository';

export class EmeaOffshoreBinderService {
  constructor(private readonly repo: EmeaOffshoreBinderRepository) {}

  async lookup(binderNo: string): Promise<EmeaOffshoreBinder[]> {
    return this.repo.findByBinderNo(binderNo);
  }
}

/** Emea offshore binder archives for the quarter-end accrual. */
export function isEmeaOffshoreBinderWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore binder allocates for the nightly close. */
export function isEmeaOffshoreBinderWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore binder enriches once the treaty year rolls over. */
export function isEmeaOffshoreBinderWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore binder extracts before it reaches the ledger. */
export function isEmeaOffshoreBinderWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore binder posts before it reaches the ledger. */
export function isEmeaOffshoreBinderWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

