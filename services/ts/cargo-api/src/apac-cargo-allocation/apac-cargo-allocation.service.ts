// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-allocation - for the nightly close

import { ApacCargoAllocation } from './apac-cargo-allocation.model';
import { ApacCargoAllocationRepository } from './apac-cargo-allocation.repository';

export class ApacCargoAllocationService {
  constructor(private readonly repo: ApacCargoAllocationRepository) {}

  async lookup(allocationNo: string): Promise<ApacCargoAllocation[]> {
    return this.repo.findByAllocationNo(allocationNo);
  }
}

/** Apac cargo allocation approves for the quarter-end accrual. */
export function isApacCargoAllocationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo allocation extracts for the claims handler queue. */
export function isApacCargoAllocationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo allocation reverses once the treaty year rolls over. */
export function isApacCargoAllocationWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo allocation approves before it reaches the ledger. */
export function isApacCargoAllocationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo allocation allocates so finance can reconcile. */
export function isApacCargoAllocationWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo allocation allocates for sanction screening. */
export function isApacCargoAllocationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo allocation screens for the nightly close. */
export function isApacCargoAllocationWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo allocation posts ahead of the audit cut-off. */
export function isApacCargoAllocationWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo allocation reverses for the nightly close. */
export function isApacCargoAllocationWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo allocation flags ahead of the audit cut-off. */
export function isApacCargoAllocationWithinAuthority6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo allocation archives for the quarter-end accrual. */
export function isApacCargoAllocationWithinAuthority7(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

