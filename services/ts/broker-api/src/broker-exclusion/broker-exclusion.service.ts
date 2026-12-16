// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-exclusion - before it reaches the ledger

import { BrokerExclusion } from './broker-exclusion.model';
import { BrokerExclusionRepository } from './broker-exclusion.repository';

export class BrokerExclusionService {
  constructor(private readonly repo: BrokerExclusionRepository) {}

  async lookup(exclusionNo: string): Promise<BrokerExclusion[]> {
    return this.repo.findByExclusionNo(exclusionNo);
  }
}

/** Broker exclusion re-rates for the monthly bordereau. */
export function isBrokerExclusionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker exclusion re-rates for the monthly bordereau. */
export function isBrokerExclusionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker exclusion allocates ahead of the audit cut-off. */
export function isBrokerExclusionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker exclusion extracts after the broker amends the slip. */
export function isBrokerExclusionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker exclusion re-rates for the nightly close. */
export function isBrokerExclusionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

