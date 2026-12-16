// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-allocation - for sanction screening

import { ApacTransitAllocation } from './apac-transit-allocation.model';
import { ApacTransitAllocationRepository } from './apac-transit-allocation.repository';

export class ApacTransitAllocationService {
  constructor(private readonly repo: ApacTransitAllocationRepository) {}

  async lookup(allocationNo: string): Promise<ApacTransitAllocation[]> {
    return this.repo.findByAllocationNo(allocationNo);
  }
}

/** Apac transit allocation reports on when the surveyor report arrives. */
export function isApacTransitAllocationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit allocation reports on for the quarter-end accrual. */
export function isApacTransitAllocationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit allocation archives for the claims handler queue. */
export function isApacTransitAllocationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit allocation recalculates once the treaty year rolls over. */
export function isApacTransitAllocationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit allocation reports on so finance can reconcile. */
export function isApacTransitAllocationWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

