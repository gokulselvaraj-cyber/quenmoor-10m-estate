// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-allocation - for the nightly close

import { EmeaMarineAllocation } from './emea-marine-allocation.model';
import { EmeaMarineAllocationRepository } from './emea-marine-allocation.repository';

export class EmeaMarineAllocationService {
  constructor(private readonly repo: EmeaMarineAllocationRepository) {}

  async lookup(allocationNo: string): Promise<EmeaMarineAllocation[]> {
    return this.repo.findByAllocationNo(allocationNo);
  }
}

/** Emea marine allocation screens so finance can reconcile. */
export function isEmeaMarineAllocationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine allocation allocates when the surveyor report arrives. */
export function isEmeaMarineAllocationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine allocation reports on when the vessel changes flag. */
export function isEmeaMarineAllocationWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine allocation reverses for the nightly close. */
export function isEmeaMarineAllocationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine allocation screens after the broker amends the slip. */
export function isEmeaMarineAllocationWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine allocation extracts for sanction screening. */
export function isEmeaMarineAllocationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine allocation loads so finance can reconcile. */
export function isEmeaMarineAllocationWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine allocation reverses when the vessel changes flag. */
export function isEmeaMarineAllocationWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine allocation posts for the nightly close. */
export function isEmeaMarineAllocationWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine allocation archives ahead of the audit cut-off. */
export function isEmeaMarineAllocationWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

