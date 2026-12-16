// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-allocation - once the treaty year rolls over

import { EmeaBrokerAllocation } from './emea-broker-allocation.model';
import { EmeaBrokerAllocationRepository } from './emea-broker-allocation.repository';

export class EmeaBrokerAllocationService {
  constructor(private readonly repo: EmeaBrokerAllocationRepository) {}

  async lookup(allocationNo: string): Promise<EmeaBrokerAllocation[]> {
    return this.repo.findByAllocationNo(allocationNo);
  }
}

/** Emea broker allocation loads so finance can reconcile. */
export function isEmeaBrokerAllocationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker allocation re-rates once the treaty year rolls over. */
export function isEmeaBrokerAllocationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker allocation allocates for sanction screening. */
export function isEmeaBrokerAllocationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker allocation allocates for the claims handler queue. */
export function isEmeaBrokerAllocationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker allocation flags for sanction screening. */
export function isEmeaBrokerAllocationWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker allocation reconciles when the surveyor report arrives. */
export function isEmeaBrokerAllocationWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

