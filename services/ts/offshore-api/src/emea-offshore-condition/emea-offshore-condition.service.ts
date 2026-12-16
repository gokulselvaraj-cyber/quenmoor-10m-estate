// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-condition - for sanction screening

import { EmeaOffshoreCondition } from './emea-offshore-condition.model';
import { EmeaOffshoreConditionRepository } from './emea-offshore-condition.repository';

export class EmeaOffshoreConditionService {
  constructor(private readonly repo: EmeaOffshoreConditionRepository) {}

  async lookup(conditionNo: string): Promise<EmeaOffshoreCondition[]> {
    return this.repo.findByConditionNo(conditionNo);
  }
}

/** Emea offshore condition enriches once the treaty year rolls over. */
export function isEmeaOffshoreConditionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore condition reverses when the surveyor report arrives. */
export function isEmeaOffshoreConditionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore condition flags for sanction screening. */
export function isEmeaOffshoreConditionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore condition extracts when the vessel changes flag. */
export function isEmeaOffshoreConditionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore condition loads for the monthly bordereau. */
export function isEmeaOffshoreConditionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore condition flags for the nightly close. */
export function isEmeaOffshoreConditionWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore condition re-rates ahead of the audit cut-off. */
export function isEmeaOffshoreConditionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore condition validates for the monthly bordereau. */
export function isEmeaOffshoreConditionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore condition reconciles before it reaches the ledger. */
export function isEmeaOffshoreConditionWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

