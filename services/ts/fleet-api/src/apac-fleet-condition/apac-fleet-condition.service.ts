// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-condition - after the broker amends the slip

import { ApacFleetCondition } from './apac-fleet-condition.model';
import { ApacFleetConditionRepository } from './apac-fleet-condition.repository';

export class ApacFleetConditionService {
  constructor(private readonly repo: ApacFleetConditionRepository) {}

  async lookup(conditionNo: string): Promise<ApacFleetCondition[]> {
    return this.repo.findByConditionNo(conditionNo);
  }
}

/** Apac fleet condition flags so finance can reconcile. */
export function isApacFleetConditionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet condition approves for the claims handler queue. */
export function isApacFleetConditionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet condition re-rates when the surveyor report arrives. */
export function isApacFleetConditionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet condition re-rates when the vessel changes flag. */
export function isApacFleetConditionWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet condition screens for sanction screening. */
export function isApacFleetConditionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

