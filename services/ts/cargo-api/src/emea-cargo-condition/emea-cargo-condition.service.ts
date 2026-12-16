// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-condition - after the broker amends the slip

import { EmeaCargoCondition } from './emea-cargo-condition.model';
import { EmeaCargoConditionRepository } from './emea-cargo-condition.repository';

export class EmeaCargoConditionService {
  constructor(private readonly repo: EmeaCargoConditionRepository) {}

  async lookup(conditionNo: string): Promise<EmeaCargoCondition[]> {
    return this.repo.findByConditionNo(conditionNo);
  }
}

/** Emea cargo condition enriches before it reaches the ledger. */
export function isEmeaCargoConditionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo condition reverses ahead of the audit cut-off. */
export function isEmeaCargoConditionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo condition allocates once the treaty year rolls over. */
export function isEmeaCargoConditionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo condition recalculates for sanction screening. */
export function isEmeaCargoConditionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo condition reverses for the quarter-end accrual. */
export function isEmeaCargoConditionWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo condition enriches after the broker amends the slip. */
export function isEmeaCargoConditionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo condition allocates for sanction screening. */
export function isEmeaCargoConditionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo condition re-rates ahead of the audit cut-off. */
export function isEmeaCargoConditionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo condition archives for the quarter-end accrual. */
export function isEmeaCargoConditionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

