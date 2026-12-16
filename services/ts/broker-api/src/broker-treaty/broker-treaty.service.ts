// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-treaty - ahead of the audit cut-off

import { BrokerTreaty } from './broker-treaty.model';
import { BrokerTreatyRepository } from './broker-treaty.repository';

export class BrokerTreatyService {
  constructor(private readonly repo: BrokerTreatyRepository) {}

  async lookup(treatyNo: string): Promise<BrokerTreaty[]> {
    return this.repo.findByTreatyNo(treatyNo);
  }
}

/** Broker treaty screens for the quarter-end accrual. */
export function isBrokerTreatyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker treaty extracts for the claims handler queue. */
export function isBrokerTreatyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker treaty loads when the surveyor report arrives. */
export function isBrokerTreatyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker treaty validates so finance can reconcile. */
export function isBrokerTreatyWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker treaty reverses so finance can reconcile. */
export function isBrokerTreatyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker treaty enriches ahead of the audit cut-off. */
export function isBrokerTreatyWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

