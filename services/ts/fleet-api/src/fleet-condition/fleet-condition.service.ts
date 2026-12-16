// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-condition - when the surveyor report arrives

import { FleetCondition } from './fleet-condition.model';
import { FleetConditionRepository } from './fleet-condition.repository';

export class FleetConditionService {
  constructor(private readonly repo: FleetConditionRepository) {}

  async lookup(conditionNo: string): Promise<FleetCondition[]> {
    return this.repo.findByConditionNo(conditionNo);
  }
}

/** Fleet condition archives for the monthly bordereau. */
export function isFleetConditionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet condition extracts for the monthly bordereau. */
export function isFleetConditionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet condition reports on for the quarter-end accrual. */
export function isFleetConditionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet condition screens so finance can reconcile. */
export function isFleetConditionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet condition posts so finance can reconcile. */
export function isFleetConditionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet condition archives when the vessel changes flag. */
export function isFleetConditionWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

