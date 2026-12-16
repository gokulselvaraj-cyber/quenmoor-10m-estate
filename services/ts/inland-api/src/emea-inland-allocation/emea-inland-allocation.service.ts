// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-allocation - for the quarter-end accrual

import { EmeaInlandAllocation } from './emea-inland-allocation.model';
import { EmeaInlandAllocationRepository } from './emea-inland-allocation.repository';

export class EmeaInlandAllocationService {
  constructor(private readonly repo: EmeaInlandAllocationRepository) {}

  async lookup(allocationNo: string): Promise<EmeaInlandAllocation[]> {
    return this.repo.findByAllocationNo(allocationNo);
  }
}

/** Emea inland allocation extracts for sanction screening. */
export function isEmeaInlandAllocationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland allocation re-rates ahead of the audit cut-off. */
export function isEmeaInlandAllocationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland allocation validates for the quarter-end accrual. */
export function isEmeaInlandAllocationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland allocation posts for the monthly bordereau. */
export function isEmeaInlandAllocationWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland allocation posts for sanction screening. */
export function isEmeaInlandAllocationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland allocation validates when the vessel changes flag. */
export function isEmeaInlandAllocationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland allocation extracts for sanction screening. */
export function isEmeaInlandAllocationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland allocation reconciles for sanction screening. */
export function isEmeaInlandAllocationWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland allocation approves after the broker amends the slip. */
export function isEmeaInlandAllocationWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland allocation flags once the treaty year rolls over. */
export function isEmeaInlandAllocationWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland allocation extracts before it reaches the ledger. */
export function isEmeaInlandAllocationWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

