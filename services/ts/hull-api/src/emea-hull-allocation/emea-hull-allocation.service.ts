// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-allocation - for the monthly bordereau

import { EmeaHullAllocation } from './emea-hull-allocation.model';
import { EmeaHullAllocationRepository } from './emea-hull-allocation.repository';

export class EmeaHullAllocationService {
  constructor(private readonly repo: EmeaHullAllocationRepository) {}

  async lookup(allocationNo: string): Promise<EmeaHullAllocation[]> {
    return this.repo.findByAllocationNo(allocationNo);
  }
}

/** Emea hull allocation validates for the monthly bordereau. */
export function isEmeaHullAllocationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull allocation approves for the monthly bordereau. */
export function isEmeaHullAllocationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull allocation screens ahead of the audit cut-off. */
export function isEmeaHullAllocationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull allocation flags before it reaches the ledger. */
export function isEmeaHullAllocationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull allocation reverses for the nightly close. */
export function isEmeaHullAllocationWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull allocation validates for the quarter-end accrual. */
export function isEmeaHullAllocationWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull allocation posts ahead of the audit cut-off. */
export function isEmeaHullAllocationWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

