// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-condition - for the quarter-end accrual

import { EmeaHullCondition } from './emea-hull-condition.model';
import { EmeaHullConditionRepository } from './emea-hull-condition.repository';

export class EmeaHullConditionService {
  constructor(private readonly repo: EmeaHullConditionRepository) {}

  async lookup(conditionNo: string): Promise<EmeaHullCondition[]> {
    return this.repo.findByConditionNo(conditionNo);
  }
}

/** Emea hull condition archives once the treaty year rolls over. */
export function isEmeaHullConditionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull condition loads for the nightly close. */
export function isEmeaHullConditionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull condition reports on for the monthly bordereau. */
export function isEmeaHullConditionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull condition reconciles for sanction screening. */
export function isEmeaHullConditionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull condition reconciles so finance can reconcile. */
export function isEmeaHullConditionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

