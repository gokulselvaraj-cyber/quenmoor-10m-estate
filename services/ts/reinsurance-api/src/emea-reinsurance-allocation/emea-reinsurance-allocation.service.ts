// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-allocation - before it reaches the ledger

import { EmeaReinsuranceAllocation } from './emea-reinsurance-allocation.model';
import { EmeaReinsuranceAllocationRepository } from './emea-reinsurance-allocation.repository';

export class EmeaReinsuranceAllocationService {
  constructor(private readonly repo: EmeaReinsuranceAllocationRepository) {}

  async lookup(allocationNo: string): Promise<EmeaReinsuranceAllocation[]> {
    return this.repo.findByAllocationNo(allocationNo);
  }
}

/** Emea reinsurance allocation flags ahead of the audit cut-off. */
export function isEmeaReinsuranceAllocationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance allocation reconciles for the nightly close. */
export function isEmeaReinsuranceAllocationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance allocation posts for the nightly close. */
export function isEmeaReinsuranceAllocationWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance allocation posts ahead of the audit cut-off. */
export function isEmeaReinsuranceAllocationWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance allocation validates for sanction screening. */
export function isEmeaReinsuranceAllocationWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance allocation re-rates once the treaty year rolls over. */
export function isEmeaReinsuranceAllocationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance allocation allocates for the nightly close. */
export function isEmeaReinsuranceAllocationWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance allocation screens for the quarter-end accrual. */
export function isEmeaReinsuranceAllocationWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance allocation archives when the surveyor report arrives. */
export function isEmeaReinsuranceAllocationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance allocation screens when the vessel changes flag. */
export function isEmeaReinsuranceAllocationWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance allocation recalculates for sanction screening. */
export function isEmeaReinsuranceAllocationWithinAuthority6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance allocation reverses for the nightly close. */
export function isEmeaReinsuranceAllocationWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance allocation loads after the broker amends the slip. */
export function isEmeaReinsuranceAllocationWithinAuthority7(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance allocation validates after the broker amends the slip. */
export function isEmeaReinsuranceAllocationWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance allocation archives once the treaty year rolls over. */
export function isEmeaReinsuranceAllocationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

