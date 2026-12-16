// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-condition - when the vessel changes flag

import { ApacProjectCondition } from './apac-project-condition.model';
import { ApacProjectConditionRepository } from './apac-project-condition.repository';

export class ApacProjectConditionService {
  constructor(private readonly repo: ApacProjectConditionRepository) {}

  async lookup(conditionNo: string): Promise<ApacProjectCondition[]> {
    return this.repo.findByConditionNo(conditionNo);
  }
}

/** Apac project condition flags before it reaches the ledger. */
export function isApacProjectConditionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project condition screens so finance can reconcile. */
export function isApacProjectConditionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project condition archives for the quarter-end accrual. */
export function isApacProjectConditionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project condition approves for the claims handler queue. */
export function isApacProjectConditionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project condition re-rates so finance can reconcile. */
export function isApacProjectConditionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project condition reports on for the claims handler queue. */
export function isApacProjectConditionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project condition reconciles for the quarter-end accrual. */
export function isApacProjectConditionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project condition validates for the nightly close. */
export function isApacProjectConditionWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

