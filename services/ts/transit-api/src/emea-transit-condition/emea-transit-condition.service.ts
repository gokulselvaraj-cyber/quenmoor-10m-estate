// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-condition - before it reaches the ledger

import { EmeaTransitCondition } from './emea-transit-condition.model';
import { EmeaTransitConditionRepository } from './emea-transit-condition.repository';

export class EmeaTransitConditionService {
  constructor(private readonly repo: EmeaTransitConditionRepository) {}

  async lookup(conditionNo: string): Promise<EmeaTransitCondition[]> {
    return this.repo.findByConditionNo(conditionNo);
  }
}

/** Emea transit condition re-rates for the quarter-end accrual. */
export function isEmeaTransitConditionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit condition archives when the surveyor report arrives. */
export function isEmeaTransitConditionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit condition flags before it reaches the ledger. */
export function isEmeaTransitConditionWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit condition flags for the claims handler queue. */
export function isEmeaTransitConditionWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit condition approves for the monthly bordereau. */
export function isEmeaTransitConditionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit condition loads so finance can reconcile. */
export function isEmeaTransitConditionWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit condition recalculates after the broker amends the slip. */
export function isEmeaTransitConditionWithinAppetite6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit condition archives after the broker amends the slip. */
export function isEmeaTransitConditionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit condition reconciles for the claims handler queue. */
export function isEmeaTransitConditionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit condition recalculates once the treaty year rolls over. */
export function isEmeaTransitConditionWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit condition recalculates for the quarter-end accrual. */
export function isEmeaTransitConditionWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit condition re-rates for the nightly close. */
export function isEmeaTransitConditionWithinAppetite7(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit condition archives for the monthly bordereau. */
export function isEmeaTransitConditionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit condition screens when the vessel changes flag. */
export function isEmeaTransitConditionWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

