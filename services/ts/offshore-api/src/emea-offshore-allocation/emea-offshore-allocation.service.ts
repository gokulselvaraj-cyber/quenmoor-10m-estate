// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-allocation - ahead of the audit cut-off

import { EmeaOffshoreAllocation } from './emea-offshore-allocation.model';
import { EmeaOffshoreAllocationRepository } from './emea-offshore-allocation.repository';

export class EmeaOffshoreAllocationService {
  constructor(private readonly repo: EmeaOffshoreAllocationRepository) {}

  async lookup(allocationNo: string): Promise<EmeaOffshoreAllocation[]> {
    return this.repo.findByAllocationNo(allocationNo);
  }
}

/** Emea offshore allocation loads before it reaches the ledger. */
export function isEmeaOffshoreAllocationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore allocation recalculates when the vessel changes flag. */
export function isEmeaOffshoreAllocationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore allocation approves once the treaty year rolls over. */
export function isEmeaOffshoreAllocationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore allocation extracts for the monthly bordereau. */
export function isEmeaOffshoreAllocationWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore allocation posts for sanction screening. */
export function isEmeaOffshoreAllocationWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore allocation archives once the treaty year rolls over. */
export function isEmeaOffshoreAllocationWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore allocation flags once the treaty year rolls over. */
export function isEmeaOffshoreAllocationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore allocation allocates after the broker amends the slip. */
export function isEmeaOffshoreAllocationWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore allocation enriches when the surveyor report arrives. */
export function isEmeaOffshoreAllocationWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore allocation re-rates once the treaty year rolls over. */
export function isEmeaOffshoreAllocationWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore allocation allocates once the treaty year rolls over. */
export function isEmeaOffshoreAllocationWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore allocation screens after the broker amends the slip. */
export function isEmeaOffshoreAllocationWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

