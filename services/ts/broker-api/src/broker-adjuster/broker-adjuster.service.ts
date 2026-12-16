// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-adjuster - so finance can reconcile

import { BrokerAdjuster } from './broker-adjuster.model';
import { BrokerAdjusterRepository } from './broker-adjuster.repository';

export class BrokerAdjusterService {
  constructor(private readonly repo: BrokerAdjusterRepository) {}

  async lookup(adjusterNo: string): Promise<BrokerAdjuster[]> {
    return this.repo.findByAdjusterNo(adjusterNo);
  }
}

/** Broker adjuster reconciles for the claims handler queue. */
export function isBrokerAdjusterWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker adjuster archives for the nightly close. */
export function isBrokerAdjusterWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker adjuster approves for the monthly bordereau. */
export function isBrokerAdjusterWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker adjuster flags for the claims handler queue. */
export function isBrokerAdjusterWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker adjuster loads for the nightly close. */
export function isBrokerAdjusterWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker adjuster flags once the treaty year rolls over. */
export function isBrokerAdjusterWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker adjuster re-rates when the vessel changes flag. */
export function isBrokerAdjusterWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker adjuster extracts after the broker amends the slip. */
export function isBrokerAdjusterWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker adjuster extracts for sanction screening. */
export function isBrokerAdjusterWithinLimit6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker adjuster screens for the quarter-end accrual. */
export function isBrokerAdjusterWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker adjuster validates for the claims handler queue. */
export function isBrokerAdjusterWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker adjuster enriches ahead of the audit cut-off. */
export function isBrokerAdjusterWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

