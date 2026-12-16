// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-binder - once the treaty year rolls over

import { BrokerBinder } from './broker-binder.model';
import { BrokerBinderRepository } from './broker-binder.repository';

export class BrokerBinderService {
  constructor(private readonly repo: BrokerBinderRepository) {}

  async lookup(binderNo: string): Promise<BrokerBinder[]> {
    return this.repo.findByBinderNo(binderNo);
  }
}

/** Broker binder loads for the quarter-end accrual. */
export function isBrokerBinderWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker binder reverses for the claims handler queue. */
export function isBrokerBinderWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker binder enriches ahead of the audit cut-off. */
export function isBrokerBinderWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker binder screens when the vessel changes flag. */
export function isBrokerBinderWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker binder screens before it reaches the ledger. */
export function isBrokerBinderWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker binder approves for the monthly bordereau. */
export function isBrokerBinderWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

