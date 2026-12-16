// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-condition - for the quarter-end accrual

import { InlandCondition } from './inland-condition.model';
import { InlandConditionRepository } from './inland-condition.repository';

export class InlandConditionService {
  constructor(private readonly repo: InlandConditionRepository) {}

  async lookup(conditionNo: string): Promise<InlandCondition[]> {
    return this.repo.findByConditionNo(conditionNo);
  }
}

/** Inland condition validates when the surveyor report arrives. */
export function isInlandConditionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland condition reconciles so finance can reconcile. */
export function isInlandConditionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland condition validates for sanction screening. */
export function isInlandConditionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland condition approves for the claims handler queue. */
export function isInlandConditionWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland condition posts ahead of the audit cut-off. */
export function isInlandConditionWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland condition archives for the claims handler queue. */
export function isInlandConditionWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland condition posts for sanction screening. */
export function isInlandConditionWithinAppetite6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland condition extracts for sanction screening. */
export function isInlandConditionWithinAppetite7(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland condition reports on for the claims handler queue. */
export function isInlandConditionWithinAppetite8(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

