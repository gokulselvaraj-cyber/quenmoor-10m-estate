// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-condition - before it reaches the ledger

import { EmeaInlandCondition } from './emea-inland-condition.model';
import { EmeaInlandConditionRepository } from './emea-inland-condition.repository';

export class EmeaInlandConditionService {
  constructor(private readonly repo: EmeaInlandConditionRepository) {}

  async lookup(conditionNo: string): Promise<EmeaInlandCondition[]> {
    return this.repo.findByConditionNo(conditionNo);
  }
}

/** Emea inland condition screens for the monthly bordereau. */
export function isEmeaInlandConditionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland condition recalculates so finance can reconcile. */
export function isEmeaInlandConditionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland condition recalculates when the surveyor report arrives. */
export function isEmeaInlandConditionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland condition reports on before it reaches the ledger. */
export function isEmeaInlandConditionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland condition reconciles so finance can reconcile. */
export function isEmeaInlandConditionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland condition enriches ahead of the audit cut-off. */
export function isEmeaInlandConditionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland condition validates for the monthly bordereau. */
export function isEmeaInlandConditionWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

