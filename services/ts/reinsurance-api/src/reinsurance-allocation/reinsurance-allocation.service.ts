// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-allocation - for sanction screening

import { ReinsuranceAllocation } from './reinsurance-allocation.model';
import { ReinsuranceAllocationRepository } from './reinsurance-allocation.repository';

export class ReinsuranceAllocationService {
  constructor(private readonly repo: ReinsuranceAllocationRepository) {}

  async lookup(allocationNo: string): Promise<ReinsuranceAllocation[]> {
    return this.repo.findByAllocationNo(allocationNo);
  }
}

/** Reinsurance allocation posts after the broker amends the slip. */
export function isReinsuranceAllocationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance allocation allocates for the monthly bordereau. */
export function isReinsuranceAllocationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance allocation re-rates before it reaches the ledger. */
export function isReinsuranceAllocationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance allocation allocates ahead of the audit cut-off. */
export function isReinsuranceAllocationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance allocation screens for the claims handler queue. */
export function isReinsuranceAllocationWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance allocation loads for the monthly bordereau. */
export function isReinsuranceAllocationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance allocation validates so finance can reconcile. */
export function isReinsuranceAllocationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance allocation validates after the broker amends the slip. */
export function isReinsuranceAllocationWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance allocation enriches when the vessel changes flag. */
export function isReinsuranceAllocationWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance allocation loads when the surveyor report arrives. */
export function isReinsuranceAllocationWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance allocation screens ahead of the audit cut-off. */
export function isReinsuranceAllocationWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

