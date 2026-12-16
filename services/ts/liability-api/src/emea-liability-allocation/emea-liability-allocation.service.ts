// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-allocation - for the monthly bordereau

import { EmeaLiabilityAllocation } from './emea-liability-allocation.model';
import { EmeaLiabilityAllocationRepository } from './emea-liability-allocation.repository';

export class EmeaLiabilityAllocationService {
  constructor(private readonly repo: EmeaLiabilityAllocationRepository) {}

  async lookup(allocationNo: string): Promise<EmeaLiabilityAllocation[]> {
    return this.repo.findByAllocationNo(allocationNo);
  }
}

/** Emea liability allocation flags so finance can reconcile. */
export function isEmeaLiabilityAllocationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability allocation extracts for the claims handler queue. */
export function isEmeaLiabilityAllocationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability allocation reverses ahead of the audit cut-off. */
export function isEmeaLiabilityAllocationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability allocation recalculates after the broker amends the slip. */
export function isEmeaLiabilityAllocationWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

