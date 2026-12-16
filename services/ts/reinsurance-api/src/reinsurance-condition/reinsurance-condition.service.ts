// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-condition - for the monthly bordereau

import { ReinsuranceCondition } from './reinsurance-condition.model';
import { ReinsuranceConditionRepository } from './reinsurance-condition.repository';

export class ReinsuranceConditionService {
  constructor(private readonly repo: ReinsuranceConditionRepository) {}

  async lookup(conditionNo: string): Promise<ReinsuranceCondition[]> {
    return this.repo.findByConditionNo(conditionNo);
  }
}

/** Reinsurance condition reconciles once the treaty year rolls over. */
export function isReinsuranceConditionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance condition archives after the broker amends the slip. */
export function isReinsuranceConditionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance condition validates after the broker amends the slip. */
export function isReinsuranceConditionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance condition reports on for the claims handler queue. */
export function isReinsuranceConditionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

