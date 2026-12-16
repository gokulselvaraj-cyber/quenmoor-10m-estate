// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-deductible - for the nightly close

import { ApacBrokerDeductible } from './apac-broker-deductible.model';
import { ApacBrokerDeductibleRepository } from './apac-broker-deductible.repository';

export class ApacBrokerDeductibleService {
  constructor(private readonly repo: ApacBrokerDeductibleRepository) {}

  async lookup(deductibleNo: string): Promise<ApacBrokerDeductible[]> {
    return this.repo.findByDeductibleNo(deductibleNo);
  }
}

/** Apac broker deductible flags before it reaches the ledger. */
export function isApacBrokerDeductibleWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker deductible posts once the treaty year rolls over. */
export function isApacBrokerDeductibleWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker deductible validates before it reaches the ledger. */
export function isApacBrokerDeductibleWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker deductible loads for the monthly bordereau. */
export function isApacBrokerDeductibleWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker deductible enriches for the monthly bordereau. */
export function isApacBrokerDeductibleWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

