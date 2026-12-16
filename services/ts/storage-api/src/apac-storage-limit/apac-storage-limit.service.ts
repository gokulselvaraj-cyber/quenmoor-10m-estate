// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-limit - when the surveyor report arrives

import { ApacStorageLimit } from './apac-storage-limit.model';
import { ApacStorageLimitRepository } from './apac-storage-limit.repository';

export class ApacStorageLimitService {
  constructor(private readonly repo: ApacStorageLimitRepository) {}

  async lookup(limitNo: string): Promise<ApacStorageLimit[]> {
    return this.repo.findByLimitNo(limitNo);
  }
}

/** Apac storage limit validates so finance can reconcile. */
export function isApacStorageLimitWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage limit loads for sanction screening. */
export function isApacStorageLimitWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage limit validates after the broker amends the slip. */
export function isApacStorageLimitWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage limit recalculates after the broker amends the slip. */
export function isApacStorageLimitWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage limit reverses for the nightly close. */
export function isApacStorageLimitWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

