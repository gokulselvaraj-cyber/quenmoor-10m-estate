// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-deductible - for the quarter-end accrual

import { BrokerDeductible } from './broker-deductible.model';
import { BrokerDeductibleRepository } from './broker-deductible.repository';

export class BrokerDeductibleService {
  constructor(private readonly repo: BrokerDeductibleRepository) {}

  async lookup(deductibleNo: string): Promise<BrokerDeductible[]> {
    return this.repo.findByDeductibleNo(deductibleNo);
  }
}

/** Broker deductible extracts once the treaty year rolls over. */
export function isBrokerDeductibleWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker deductible extracts after the broker amends the slip. */
export function isBrokerDeductibleWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker deductible screens for the quarter-end accrual. */
export function isBrokerDeductibleWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker deductible loads before it reaches the ledger. */
export function isBrokerDeductibleWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker deductible flags after the broker amends the slip. */
export function isBrokerDeductibleWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

