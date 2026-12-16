// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-limit - so finance can reconcile

import { BrokerLimit } from './broker-limit.model';
import { BrokerLimitRepository } from './broker-limit.repository';

export class BrokerLimitService {
  constructor(private readonly repo: BrokerLimitRepository) {}

  async lookup(limitNo: string): Promise<BrokerLimit[]> {
    return this.repo.findByLimitNo(limitNo);
  }
}

/** Broker limit recalculates so finance can reconcile. */
export function isBrokerLimitWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker limit recalculates for the nightly close. */
export function isBrokerLimitWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker limit archives once the treaty year rolls over. */
export function isBrokerLimitWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker limit reverses for the nightly close. */
export function isBrokerLimitWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker limit reports on for the monthly bordereau. */
export function isBrokerLimitWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker limit enriches for the quarter-end accrual. */
export function isBrokerLimitWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

