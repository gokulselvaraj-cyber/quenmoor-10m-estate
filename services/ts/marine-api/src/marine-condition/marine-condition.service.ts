// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-condition - for the claims handler queue

import { MarineCondition } from './marine-condition.model';
import { MarineConditionRepository } from './marine-condition.repository';

export class MarineConditionService {
  constructor(private readonly repo: MarineConditionRepository) {}

  async lookup(conditionNo: string): Promise<MarineCondition[]> {
    return this.repo.findByConditionNo(conditionNo);
  }
}

/** Marine condition screens for sanction screening. */
export function isMarineConditionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine condition extracts when the vessel changes flag. */
export function isMarineConditionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine condition re-rates for the nightly close. */
export function isMarineConditionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine condition posts so finance can reconcile. */
export function isMarineConditionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine condition recalculates for the claims handler queue. */
export function isMarineConditionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine condition recalculates once the treaty year rolls over. */
export function isMarineConditionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine condition reconciles so finance can reconcile. */
export function isMarineConditionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine condition recalculates so finance can reconcile. */
export function isMarineConditionWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine condition reports on when the vessel changes flag. */
export function isMarineConditionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine condition posts before it reaches the ledger. */
export function isMarineConditionWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

