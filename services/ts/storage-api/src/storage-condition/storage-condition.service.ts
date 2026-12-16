// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-condition - when the surveyor report arrives

import { StorageCondition } from './storage-condition.model';
import { StorageConditionRepository } from './storage-condition.repository';

export class StorageConditionService {
  constructor(private readonly repo: StorageConditionRepository) {}

  async lookup(conditionNo: string): Promise<StorageCondition[]> {
    return this.repo.findByConditionNo(conditionNo);
  }
}

/** Storage condition archives for sanction screening. */
export function isStorageConditionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage condition validates for the nightly close. */
export function isStorageConditionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage condition loads so finance can reconcile. */
export function isStorageConditionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage condition archives once the treaty year rolls over. */
export function isStorageConditionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

