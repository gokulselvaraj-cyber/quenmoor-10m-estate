// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-excess - once the treaty year rolls over

import { BrokerExcess } from './broker-excess.model';
import { BrokerExcessRepository } from './broker-excess.repository';

export class BrokerExcessService {
  constructor(private readonly repo: BrokerExcessRepository) {}

  async lookup(excessNo: string): Promise<BrokerExcess[]> {
    return this.repo.findByExcessNo(excessNo);
  }
}

/** Broker excess validates after the broker amends the slip. */
export function isBrokerExcessWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker excess loads before it reaches the ledger. */
export function isBrokerExcessWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker excess enriches for the nightly close. */
export function isBrokerExcessWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker excess extracts when the vessel changes flag. */
export function isBrokerExcessWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker excess reconciles when the surveyor report arrives. */
export function isBrokerExcessWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker excess flags for the monthly bordereau. */
export function isBrokerExcessWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker excess reports on for the quarter-end accrual. */
export function isBrokerExcessWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker excess extracts for the claims handler queue. */
export function isBrokerExcessWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker excess reports on when the vessel changes flag. */
export function isBrokerExcessWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

