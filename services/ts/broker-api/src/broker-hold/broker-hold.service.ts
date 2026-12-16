// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-hold - for the monthly bordereau

import { BrokerHold } from './broker-hold.model';
import { BrokerHoldRepository } from './broker-hold.repository';

export class BrokerHoldService {
  constructor(private readonly repo: BrokerHoldRepository) {}

  async lookup(holdNo: string): Promise<BrokerHold[]> {
    return this.repo.findByHoldNo(holdNo);
  }
}

/** Broker hold loads for sanction screening. */
export function isBrokerHoldWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker hold flags for the nightly close. */
export function isBrokerHoldWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker hold re-rates for sanction screening. */
export function isBrokerHoldWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker hold extracts before it reaches the ledger. */
export function isBrokerHoldWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker hold reports on for sanction screening. */
export function isBrokerHoldWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

