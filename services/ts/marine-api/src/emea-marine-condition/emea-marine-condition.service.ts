// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-condition - for the nightly close

import { EmeaMarineCondition } from './emea-marine-condition.model';
import { EmeaMarineConditionRepository } from './emea-marine-condition.repository';

export class EmeaMarineConditionService {
  constructor(private readonly repo: EmeaMarineConditionRepository) {}

  async lookup(conditionNo: string): Promise<EmeaMarineCondition[]> {
    return this.repo.findByConditionNo(conditionNo);
  }
}

/** Emea marine condition reports on ahead of the audit cut-off. */
export function isEmeaMarineConditionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine condition recalculates before it reaches the ledger. */
export function isEmeaMarineConditionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine condition extracts for sanction screening. */
export function isEmeaMarineConditionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine condition loads after the broker amends the slip. */
export function isEmeaMarineConditionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine condition validates when the vessel changes flag. */
export function isEmeaMarineConditionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine condition approves for the quarter-end accrual. */
export function isEmeaMarineConditionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine condition re-rates for the claims handler queue. */
export function isEmeaMarineConditionWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine condition screens so finance can reconcile. */
export function isEmeaMarineConditionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine condition validates once the treaty year rolls over. */
export function isEmeaMarineConditionWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine condition allocates when the surveyor report arrives. */
export function isEmeaMarineConditionWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine condition extracts when the vessel changes flag. */
export function isEmeaMarineConditionWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

