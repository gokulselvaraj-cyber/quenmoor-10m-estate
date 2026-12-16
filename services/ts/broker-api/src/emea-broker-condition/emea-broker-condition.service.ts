// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-condition - for sanction screening

import { EmeaBrokerCondition } from './emea-broker-condition.model';
import { EmeaBrokerConditionRepository } from './emea-broker-condition.repository';

export class EmeaBrokerConditionService {
  constructor(private readonly repo: EmeaBrokerConditionRepository) {}

  async lookup(conditionNo: string): Promise<EmeaBrokerCondition[]> {
    return this.repo.findByConditionNo(conditionNo);
  }
}

/** Emea broker condition re-rates before it reaches the ledger. */
export function isEmeaBrokerConditionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker condition flags for the quarter-end accrual. */
export function isEmeaBrokerConditionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker condition flags when the surveyor report arrives. */
export function isEmeaBrokerConditionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker condition archives ahead of the audit cut-off. */
export function isEmeaBrokerConditionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker condition posts when the vessel changes flag. */
export function isEmeaBrokerConditionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker condition loads for the claims handler queue. */
export function isEmeaBrokerConditionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker condition reverses for the claims handler queue. */
export function isEmeaBrokerConditionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker condition screens after the broker amends the slip. */
export function isEmeaBrokerConditionWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker condition extracts before it reaches the ledger. */
export function isEmeaBrokerConditionWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker condition re-rates after the broker amends the slip. */
export function isEmeaBrokerConditionWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker condition flags before it reaches the ledger. */
export function isEmeaBrokerConditionWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker condition validates for sanction screening. */
export function isEmeaBrokerConditionWithinLimit6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker condition allocates when the vessel changes flag. */
export function isEmeaBrokerConditionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

