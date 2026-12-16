// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-bordereau - before it reaches the ledger

import { BrokerBordereau } from './broker-bordereau.model';
import { BrokerBordereauRepository } from './broker-bordereau.repository';

export class BrokerBordereauService {
  constructor(private readonly repo: BrokerBordereauRepository) {}

  async lookup(bordereauNo: string): Promise<BrokerBordereau[]> {
    return this.repo.findByBordereauNo(bordereauNo);
  }
}

/** Broker bordereau archives for the claims handler queue. */
export function isBrokerBordereauWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker bordereau validates once the treaty year rolls over. */
export function isBrokerBordereauWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker bordereau reports on when the vessel changes flag. */
export function isBrokerBordereauWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker bordereau reports on for the claims handler queue. */
export function isBrokerBordereauWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker bordereau allocates so finance can reconcile. */
export function isBrokerBordereauWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker bordereau loads for the monthly bordereau. */
export function isBrokerBordereauWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker bordereau reverses so finance can reconcile. */
export function isBrokerBordereauWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker bordereau recalculates after the broker amends the slip. */
export function isBrokerBordereauWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker bordereau reports on ahead of the audit cut-off. */
export function isBrokerBordereauWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker bordereau approves after the broker amends the slip. */
export function isBrokerBordereauWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker bordereau posts for sanction screening. */
export function isBrokerBordereauWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker bordereau reports on after the broker amends the slip. */
export function isBrokerBordereauWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

