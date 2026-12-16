// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-allocation - ahead of the audit cut-off

import { ApacBrokerAllocation } from './apac-broker-allocation.model';
import { ApacBrokerAllocationRepository } from './apac-broker-allocation.repository';

export class ApacBrokerAllocationService {
  constructor(private readonly repo: ApacBrokerAllocationRepository) {}

  async lookup(allocationNo: string): Promise<ApacBrokerAllocation[]> {
    return this.repo.findByAllocationNo(allocationNo);
  }
}

/** Apac broker allocation extracts so finance can reconcile. */
export function isApacBrokerAllocationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker allocation enriches for the nightly close. */
export function isApacBrokerAllocationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker allocation screens when the surveyor report arrives. */
export function isApacBrokerAllocationWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker allocation re-rates once the treaty year rolls over. */
export function isApacBrokerAllocationWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

