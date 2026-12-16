// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-condition - after the broker amends the slip

import { ApacLiabilityCondition } from './apac-liability-condition.model';
import { ApacLiabilityConditionRepository } from './apac-liability-condition.repository';

export class ApacLiabilityConditionService {
  constructor(private readonly repo: ApacLiabilityConditionRepository) {}

  async lookup(conditionNo: string): Promise<ApacLiabilityCondition[]> {
    return this.repo.findByConditionNo(conditionNo);
  }
}

/** Apac liability condition posts when the vessel changes flag. */
export function isApacLiabilityConditionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability condition enriches for the monthly bordereau. */
export function isApacLiabilityConditionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability condition reports on for the claims handler queue. */
export function isApacLiabilityConditionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability condition extracts so finance can reconcile. */
export function isApacLiabilityConditionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability condition reverses for the quarter-end accrual. */
export function isApacLiabilityConditionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability condition reverses once the treaty year rolls over. */
export function isApacLiabilityConditionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability condition flags when the surveyor report arrives. */
export function isApacLiabilityConditionWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability condition screens when the surveyor report arrives. */
export function isApacLiabilityConditionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability condition loads for the monthly bordereau. */
export function isApacLiabilityConditionWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability condition reports on for the claims handler queue. */
export function isApacLiabilityConditionWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability condition re-rates when the surveyor report arrives. */
export function isApacLiabilityConditionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability condition screens when the surveyor report arrives. */
export function isApacLiabilityConditionWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability condition reverses once the treaty year rolls over. */
export function isApacLiabilityConditionWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability condition reports on ahead of the audit cut-off. */
export function isApacLiabilityConditionWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability condition validates for sanction screening. */
export function isApacLiabilityConditionWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

