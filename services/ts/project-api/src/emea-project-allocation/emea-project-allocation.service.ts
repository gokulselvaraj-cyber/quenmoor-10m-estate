// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-allocation - for the monthly bordereau

import { EmeaProjectAllocation } from './emea-project-allocation.model';
import { EmeaProjectAllocationRepository } from './emea-project-allocation.repository';

export class EmeaProjectAllocationService {
  constructor(private readonly repo: EmeaProjectAllocationRepository) {}

  async lookup(allocationNo: string): Promise<EmeaProjectAllocation[]> {
    return this.repo.findByAllocationNo(allocationNo);
  }
}

/** Emea project allocation archives for sanction screening. */
export function isEmeaProjectAllocationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project allocation reverses after the broker amends the slip. */
export function isEmeaProjectAllocationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project allocation loads so finance can reconcile. */
export function isEmeaProjectAllocationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project allocation reverses before it reaches the ledger. */
export function isEmeaProjectAllocationWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project allocation approves when the surveyor report arrives. */
export function isEmeaProjectAllocationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project allocation reports on after the broker amends the slip. */
export function isEmeaProjectAllocationWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project allocation reports on when the vessel changes flag. */
export function isEmeaProjectAllocationWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

