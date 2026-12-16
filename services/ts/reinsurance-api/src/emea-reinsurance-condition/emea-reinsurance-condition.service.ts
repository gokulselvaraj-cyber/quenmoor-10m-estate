// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-condition - so finance can reconcile

import { EmeaReinsuranceCondition } from './emea-reinsurance-condition.model';
import { EmeaReinsuranceConditionRepository } from './emea-reinsurance-condition.repository';

export class EmeaReinsuranceConditionService {
  constructor(private readonly repo: EmeaReinsuranceConditionRepository) {}

  async lookup(conditionNo: string): Promise<EmeaReinsuranceCondition[]> {
    return this.repo.findByConditionNo(conditionNo);
  }
}

/** Emea reinsurance condition recalculates for the nightly close. */
export function isEmeaReinsuranceConditionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance condition enriches for the quarter-end accrual. */
export function isEmeaReinsuranceConditionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance condition recalculates when the surveyor report arrives. */
export function isEmeaReinsuranceConditionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance condition reconciles so finance can reconcile. */
export function isEmeaReinsuranceConditionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance condition approves before it reaches the ledger. */
export function isEmeaReinsuranceConditionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance condition posts so finance can reconcile. */
export function isEmeaReinsuranceConditionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance condition screens ahead of the audit cut-off. */
export function isEmeaReinsuranceConditionWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance condition recalculates so finance can reconcile. */
export function isEmeaReinsuranceConditionWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance condition archives for the monthly bordereau. */
export function isEmeaReinsuranceConditionWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance condition archives ahead of the audit cut-off. */
export function isEmeaReinsuranceConditionWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance condition flags when the vessel changes flag. */
export function isEmeaReinsuranceConditionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance condition flags for sanction screening. */
export function isEmeaReinsuranceConditionWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance condition validates when the surveyor report arrives. */
export function isEmeaReinsuranceConditionWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

