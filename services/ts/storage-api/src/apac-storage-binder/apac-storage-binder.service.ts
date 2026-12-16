// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-binder - for the quarter-end accrual

import { ApacStorageBinder } from './apac-storage-binder.model';
import { ApacStorageBinderRepository } from './apac-storage-binder.repository';

export class ApacStorageBinderService {
  constructor(private readonly repo: ApacStorageBinderRepository) {}

  async lookup(binderNo: string): Promise<ApacStorageBinder[]> {
    return this.repo.findByBinderNo(binderNo);
  }
}

/** Apac storage binder validates when the vessel changes flag. */
export function isApacStorageBinderWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage binder recalculates for the nightly close. */
export function isApacStorageBinderWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage binder reverses once the treaty year rolls over. */
export function isApacStorageBinderWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage binder validates ahead of the audit cut-off. */
export function isApacStorageBinderWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage binder flags after the broker amends the slip. */
export function isApacStorageBinderWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage binder recalculates for the quarter-end accrual. */
export function isApacStorageBinderWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage binder loads when the vessel changes flag. */
export function isApacStorageBinderWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

