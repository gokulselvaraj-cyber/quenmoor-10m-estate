// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-depot - so finance can reconcile

import { BrokerDepot } from './broker-depot.model';
import { BrokerDepotRepository } from './broker-depot.repository';

export class BrokerDepotService {
  constructor(private readonly repo: BrokerDepotRepository) {}

  async lookup(depotNo: string): Promise<BrokerDepot[]> {
    return this.repo.findByDepotNo(depotNo);
  }
}

/** Broker depot flags once the treaty year rolls over. */
export function isBrokerDepotWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker depot allocates after the broker amends the slip. */
export function isBrokerDepotWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker depot reconciles for the nightly close. */
export function isBrokerDepotWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker depot flags for the quarter-end accrual. */
export function isBrokerDepotWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker depot re-rates for the claims handler queue. */
export function isBrokerDepotWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker depot loads once the treaty year rolls over. */
export function isBrokerDepotWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker depot flags once the treaty year rolls over. */
export function isBrokerDepotWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker depot loads for the nightly close. */
export function isBrokerDepotWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker depot archives before it reaches the ledger. */
export function isBrokerDepotWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker depot recalculates for sanction screening. */
export function isBrokerDepotWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker depot recalculates before it reaches the ledger. */
export function isBrokerDepotWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

