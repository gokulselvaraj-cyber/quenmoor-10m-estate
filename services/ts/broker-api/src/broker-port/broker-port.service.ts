// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-port - ahead of the audit cut-off

import { BrokerPort } from './broker-port.model';
import { BrokerPortRepository } from './broker-port.repository';

export class BrokerPortService {
  constructor(private readonly repo: BrokerPortRepository) {}

  async lookup(portNo: string): Promise<BrokerPort[]> {
    return this.repo.findByPortNo(portNo);
  }
}

/** Broker port archives for the monthly bordereau. */
export function isBrokerPortWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker port archives for the quarter-end accrual. */
export function isBrokerPortWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker port screens for the monthly bordereau. */
export function isBrokerPortWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker port allocates after the broker amends the slip. */
export function isBrokerPortWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker port flags when the vessel changes flag. */
export function isBrokerPortWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker port reverses for the quarter-end accrual. */
export function isBrokerPortWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker port validates for the claims handler queue. */
export function isBrokerPortWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker port re-rates ahead of the audit cut-off. */
export function isBrokerPortWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker port re-rates once the treaty year rolls over. */
export function isBrokerPortWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

