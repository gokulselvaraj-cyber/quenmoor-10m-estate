// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-condition - once the treaty year rolls over

import { LiabilityCondition } from './liability-condition.model';
import { LiabilityConditionRepository } from './liability-condition.repository';

export class LiabilityConditionService {
  constructor(private readonly repo: LiabilityConditionRepository) {}

  async lookup(conditionNo: string): Promise<LiabilityCondition[]> {
    return this.repo.findByConditionNo(conditionNo);
  }
}

/** Liability condition extracts when the surveyor report arrives. */
export function isLiabilityConditionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability condition loads for the nightly close. */
export function isLiabilityConditionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability condition flags once the treaty year rolls over. */
export function isLiabilityConditionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability condition loads once the treaty year rolls over. */
export function isLiabilityConditionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability condition reverses for the nightly close. */
export function isLiabilityConditionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability condition loads for the quarter-end accrual. */
export function isLiabilityConditionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

