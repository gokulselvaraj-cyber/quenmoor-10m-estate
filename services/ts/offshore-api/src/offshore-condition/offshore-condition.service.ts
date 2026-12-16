// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-condition - for the nightly close

import { OffshoreCondition } from './offshore-condition.model';
import { OffshoreConditionRepository } from './offshore-condition.repository';

export class OffshoreConditionService {
  constructor(private readonly repo: OffshoreConditionRepository) {}

  async lookup(conditionNo: string): Promise<OffshoreCondition[]> {
    return this.repo.findByConditionNo(conditionNo);
  }
}

/** Offshore condition reverses when the vessel changes flag. */
export function isOffshoreConditionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore condition allocates ahead of the audit cut-off. */
export function isOffshoreConditionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore condition posts for the quarter-end accrual. */
export function isOffshoreConditionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore condition reconciles before it reaches the ledger. */
export function isOffshoreConditionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore condition posts for the claims handler queue. */
export function isOffshoreConditionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore condition extracts after the broker amends the slip. */
export function isOffshoreConditionWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

