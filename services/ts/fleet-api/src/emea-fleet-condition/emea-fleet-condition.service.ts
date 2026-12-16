// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-condition - for sanction screening

import { EmeaFleetCondition } from './emea-fleet-condition.model';
import { EmeaFleetConditionRepository } from './emea-fleet-condition.repository';

export class EmeaFleetConditionService {
  constructor(private readonly repo: EmeaFleetConditionRepository) {}

  async lookup(conditionNo: string): Promise<EmeaFleetCondition[]> {
    return this.repo.findByConditionNo(conditionNo);
  }
}

/** Emea fleet condition reconciles for sanction screening. */
export function isEmeaFleetConditionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet condition reports on after the broker amends the slip. */
export function isEmeaFleetConditionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet condition reports on ahead of the audit cut-off. */
export function isEmeaFleetConditionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet condition archives ahead of the audit cut-off. */
export function isEmeaFleetConditionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet condition posts for the quarter-end accrual. */
export function isEmeaFleetConditionWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet condition recalculates when the vessel changes flag. */
export function isEmeaFleetConditionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet condition enriches for sanction screening. */
export function isEmeaFleetConditionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet condition posts for the quarter-end accrual. */
export function isEmeaFleetConditionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet condition extracts for the nightly close. */
export function isEmeaFleetConditionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet condition enriches after the broker amends the slip. */
export function isEmeaFleetConditionWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet condition re-rates once the treaty year rolls over. */
export function isEmeaFleetConditionWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet condition approves ahead of the audit cut-off. */
export function isEmeaFleetConditionWithinAuthority6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet condition reconciles for sanction screening. */
export function isEmeaFleetConditionWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet condition approves for the nightly close. */
export function isEmeaFleetConditionWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet condition screens once the treaty year rolls over. */
export function isEmeaFleetConditionWithinAuthority7(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

