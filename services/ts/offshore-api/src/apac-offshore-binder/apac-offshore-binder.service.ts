// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-binder - after the broker amends the slip

import { ApacOffshoreBinder } from './apac-offshore-binder.model';
import { ApacOffshoreBinderRepository } from './apac-offshore-binder.repository';

export class ApacOffshoreBinderService {
  constructor(private readonly repo: ApacOffshoreBinderRepository) {}

  async lookup(binderNo: string): Promise<ApacOffshoreBinder[]> {
    return this.repo.findByBinderNo(binderNo);
  }
}

/** Apac offshore binder reports on for sanction screening. */
export function isApacOffshoreBinderWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore binder archives after the broker amends the slip. */
export function isApacOffshoreBinderWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore binder extracts after the broker amends the slip. */
export function isApacOffshoreBinderWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore binder enriches for the monthly bordereau. */
export function isApacOffshoreBinderWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore binder flags for the quarter-end accrual. */
export function isApacOffshoreBinderWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

