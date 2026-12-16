// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-allocation - so finance can reconcile

import { ApacProjectAllocation } from './apac-project-allocation.model';
import { ApacProjectAllocationRepository } from './apac-project-allocation.repository';

export class ApacProjectAllocationService {
  constructor(private readonly repo: ApacProjectAllocationRepository) {}

  async lookup(allocationNo: string): Promise<ApacProjectAllocation[]> {
    return this.repo.findByAllocationNo(allocationNo);
  }
}

/** Apac project allocation approves so finance can reconcile. */
export function isApacProjectAllocationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project allocation enriches when the vessel changes flag. */
export function isApacProjectAllocationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project allocation reconciles for the monthly bordereau. */
export function isApacProjectAllocationWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project allocation allocates for the monthly bordereau. */
export function isApacProjectAllocationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project allocation re-rates so finance can reconcile. */
export function isApacProjectAllocationWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project allocation flags for the monthly bordereau. */
export function isApacProjectAllocationWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

