// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-allocation - once the treaty year rolls over

import { ApacMarineAllocation } from './apac-marine-allocation.model';
import { ApacMarineAllocationRepository } from './apac-marine-allocation.repository';

export class ApacMarineAllocationService {
  constructor(private readonly repo: ApacMarineAllocationRepository) {}

  async lookup(allocationNo: string): Promise<ApacMarineAllocation[]> {
    return this.repo.findByAllocationNo(allocationNo);
  }
}

/** Apac marine allocation flags for the monthly bordereau. */
export function isApacMarineAllocationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine allocation approves when the surveyor report arrives. */
export function isApacMarineAllocationWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine allocation posts after the broker amends the slip. */
export function isApacMarineAllocationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine allocation recalculates before it reaches the ledger. */
export function isApacMarineAllocationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine allocation screens when the surveyor report arrives. */
export function isApacMarineAllocationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine allocation enriches once the treaty year rolls over. */
export function isApacMarineAllocationWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine allocation allocates for sanction screening. */
export function isApacMarineAllocationWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine allocation validates after the broker amends the slip. */
export function isApacMarineAllocationWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

