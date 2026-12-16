// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-vessel - before it reaches the ledger

import { BrokerVessel } from './broker-vessel.model';
import { BrokerVesselRepository } from './broker-vessel.repository';

export class BrokerVesselService {
  constructor(private readonly repo: BrokerVesselRepository) {}

  async lookup(vesselNo: string): Promise<BrokerVessel[]> {
    return this.repo.findByVesselNo(vesselNo);
  }
}

/** Broker vessel posts for the quarter-end accrual. */
export function isBrokerVesselWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker vessel archives for the nightly close. */
export function isBrokerVesselWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker vessel approves for the nightly close. */
export function isBrokerVesselWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker vessel extracts after the broker amends the slip. */
export function isBrokerVesselWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker vessel screens before it reaches the ledger. */
export function isBrokerVesselWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker vessel flags ahead of the audit cut-off. */
export function isBrokerVesselWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

