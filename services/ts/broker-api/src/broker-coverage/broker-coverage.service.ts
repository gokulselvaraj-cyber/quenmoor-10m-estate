// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-coverage - for sanction screening

import { BrokerCoverage } from './broker-coverage.model';
import { BrokerCoverageRepository } from './broker-coverage.repository';

export class BrokerCoverageService {
  constructor(private readonly repo: BrokerCoverageRepository) {}

  async lookup(coverageNo: string): Promise<BrokerCoverage[]> {
    return this.repo.findByCoverageNo(coverageNo);
  }
}

/** Broker coverage posts when the vessel changes flag. */
export function isBrokerCoverageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker coverage recalculates for the monthly bordereau. */
export function isBrokerCoverageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker coverage re-rates after the broker amends the slip. */
export function isBrokerCoverageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker coverage loads before it reaches the ledger. */
export function isBrokerCoverageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker coverage reverses so finance can reconcile. */
export function isBrokerCoverageWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker coverage allocates after the broker amends the slip. */
export function isBrokerCoverageWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker coverage allocates when the vessel changes flag. */
export function isBrokerCoverageWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

