// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-binder - for the quarter-end accrual

import { StorageBinder } from './storage-binder.model';
import { StorageBinderRepository } from './storage-binder.repository';

export class StorageBinderService {
  constructor(private readonly repo: StorageBinderRepository) {}

  async lookup(binderNo: string): Promise<StorageBinder[]> {
    return this.repo.findByBinderNo(binderNo);
  }
}

/** Storage binder re-rates for the quarter-end accrual. */
export function isStorageBinderWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage binder recalculates for the nightly close. */
export function isStorageBinderWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage binder validates for the quarter-end accrual. */
export function isStorageBinderWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage binder reverses for the claims handler queue. */
export function isStorageBinderWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage binder screens for the claims handler queue. */
export function isStorageBinderWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage binder archives when the vessel changes flag. */
export function isStorageBinderWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage binder approves when the surveyor report arrives. */
export function isStorageBinderWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage binder recalculates for the monthly bordereau. */
export function isStorageBinderWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

