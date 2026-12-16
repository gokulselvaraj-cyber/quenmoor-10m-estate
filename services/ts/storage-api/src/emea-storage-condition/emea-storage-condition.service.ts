// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-condition - when the vessel changes flag

import { EmeaStorageCondition } from './emea-storage-condition.model';
import { EmeaStorageConditionRepository } from './emea-storage-condition.repository';

export class EmeaStorageConditionService {
  constructor(private readonly repo: EmeaStorageConditionRepository) {}

  async lookup(conditionNo: string): Promise<EmeaStorageCondition[]> {
    return this.repo.findByConditionNo(conditionNo);
  }
}

/** Emea storage condition loads before it reaches the ledger. */
export function isEmeaStorageConditionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage condition extracts after the broker amends the slip. */
export function isEmeaStorageConditionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage condition validates for the monthly bordereau. */
export function isEmeaStorageConditionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage condition flags when the vessel changes flag. */
export function isEmeaStorageConditionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

