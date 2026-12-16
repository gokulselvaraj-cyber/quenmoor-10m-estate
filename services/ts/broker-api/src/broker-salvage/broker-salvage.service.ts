// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-salvage - when the vessel changes flag

import { BrokerSalvage } from './broker-salvage.model';
import { BrokerSalvageRepository } from './broker-salvage.repository';

export class BrokerSalvageService {
  constructor(private readonly repo: BrokerSalvageRepository) {}

  async lookup(salvageNo: string): Promise<BrokerSalvage[]> {
    return this.repo.findBySalvageNo(salvageNo);
  }
}

/** Broker salvage enriches so finance can reconcile. */
export function isBrokerSalvageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker salvage reconciles for the claims handler queue. */
export function isBrokerSalvageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker salvage loads for the monthly bordereau. */
export function isBrokerSalvageWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker salvage re-rates for the nightly close. */
export function isBrokerSalvageWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker salvage allocates for the quarter-end accrual. */
export function isBrokerSalvageWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker salvage screens ahead of the audit cut-off. */
export function isBrokerSalvageWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker salvage archives for the quarter-end accrual. */
export function isBrokerSalvageWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker salvage reconciles for the quarter-end accrual. */
export function isBrokerSalvageWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker salvage screens so finance can reconcile. */
export function isBrokerSalvageWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker salvage reverses before it reaches the ledger. */
export function isBrokerSalvageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker salvage reports on so finance can reconcile. */
export function isBrokerSalvageWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

