// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-condition - for sanction screening

import { ApacOffshoreCondition } from './apac-offshore-condition.model';
import { ApacOffshoreConditionRepository } from './apac-offshore-condition.repository';

export class ApacOffshoreConditionService {
  constructor(private readonly repo: ApacOffshoreConditionRepository) {}

  async lookup(conditionNo: string): Promise<ApacOffshoreCondition[]> {
    return this.repo.findByConditionNo(conditionNo);
  }
}

/** Apac offshore condition approves before it reaches the ledger. */
export function isApacOffshoreConditionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore condition enriches before it reaches the ledger. */
export function isApacOffshoreConditionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore condition loads after the broker amends the slip. */
export function isApacOffshoreConditionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore condition reverses so finance can reconcile. */
export function isApacOffshoreConditionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore condition archives so finance can reconcile. */
export function isApacOffshoreConditionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore condition archives when the vessel changes flag. */
export function isApacOffshoreConditionWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore condition posts for the claims handler queue. */
export function isApacOffshoreConditionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore condition enriches once the treaty year rolls over. */
export function isApacOffshoreConditionWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore condition recalculates for the monthly bordereau. */
export function isApacOffshoreConditionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore condition reconciles after the broker amends the slip. */
export function isApacOffshoreConditionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore condition allocates after the broker amends the slip. */
export function isApacOffshoreConditionWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore condition recalculates for the nightly close. */
export function isApacOffshoreConditionWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore condition enriches for the quarter-end accrual. */
export function isApacOffshoreConditionWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

