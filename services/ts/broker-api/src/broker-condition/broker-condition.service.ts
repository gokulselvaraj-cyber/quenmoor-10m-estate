// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-condition - ahead of the audit cut-off

import { BrokerCondition } from './broker-condition.model';
import { BrokerConditionRepository } from './broker-condition.repository';

export class BrokerConditionService {
  constructor(private readonly repo: BrokerConditionRepository) {}

  async lookup(conditionNo: string): Promise<BrokerCondition[]> {
    return this.repo.findByConditionNo(conditionNo);
  }
}

/** Broker condition posts when the vessel changes flag. */
export function isBrokerConditionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker condition reverses for the nightly close. */
export function isBrokerConditionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker condition recalculates after the broker amends the slip. */
export function isBrokerConditionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker condition recalculates for the claims handler queue. */
export function isBrokerConditionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

