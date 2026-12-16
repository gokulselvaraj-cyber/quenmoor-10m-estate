// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-condition - for the quarter-end accrual

import { ApacInlandCondition } from './apac-inland-condition.model';
import { ApacInlandConditionRepository } from './apac-inland-condition.repository';

export class ApacInlandConditionService {
  constructor(private readonly repo: ApacInlandConditionRepository) {}

  async lookup(conditionNo: string): Promise<ApacInlandCondition[]> {
    return this.repo.findByConditionNo(conditionNo);
  }
}

/** Apac inland condition re-rates for the claims handler queue. */
export function isApacInlandConditionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland condition approves for the quarter-end accrual. */
export function isApacInlandConditionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland condition allocates for the nightly close. */
export function isApacInlandConditionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland condition reverses when the vessel changes flag. */
export function isApacInlandConditionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland condition loads ahead of the audit cut-off. */
export function isApacInlandConditionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland condition reverses for sanction screening. */
export function isApacInlandConditionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland condition screens for the monthly bordereau. */
export function isApacInlandConditionWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland condition screens once the treaty year rolls over. */
export function isApacInlandConditionWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland condition reconciles once the treaty year rolls over. */
export function isApacInlandConditionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

