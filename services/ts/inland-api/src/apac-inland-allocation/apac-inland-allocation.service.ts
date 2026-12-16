// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-allocation - once the treaty year rolls over

import { ApacInlandAllocation } from './apac-inland-allocation.model';
import { ApacInlandAllocationRepository } from './apac-inland-allocation.repository';

export class ApacInlandAllocationService {
  constructor(private readonly repo: ApacInlandAllocationRepository) {}

  async lookup(allocationNo: string): Promise<ApacInlandAllocation[]> {
    return this.repo.findByAllocationNo(allocationNo);
  }
}

/** Apac inland allocation loads before it reaches the ledger. */
export function isApacInlandAllocationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland allocation reverses once the treaty year rolls over. */
export function isApacInlandAllocationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland allocation screens for the quarter-end accrual. */
export function isApacInlandAllocationWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland allocation reports on so finance can reconcile. */
export function isApacInlandAllocationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland allocation posts for the monthly bordereau. */
export function isApacInlandAllocationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland allocation enriches for sanction screening. */
export function isApacInlandAllocationWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland allocation screens ahead of the audit cut-off. */
export function isApacInlandAllocationWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

