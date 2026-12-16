// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-exclusion - when the vessel changes flag

import { InlandExclusion } from './inland-exclusion.model';
import { InlandExclusionRepository } from './inland-exclusion.repository';

export class InlandExclusionService {
  constructor(private readonly repo: InlandExclusionRepository) {}

  async lookup(exclusionNo: string): Promise<InlandExclusion[]> {
    return this.repo.findByExclusionNo(exclusionNo);
  }
}

/** Inland exclusion enriches for the quarter-end accrual. */
export function isInlandExclusionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland exclusion archives for the quarter-end accrual. */
export function isInlandExclusionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland exclusion archives for the quarter-end accrual. */
export function isInlandExclusionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland exclusion recalculates for the quarter-end accrual. */
export function isInlandExclusionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland exclusion recalculates for the monthly bordereau. */
export function isInlandExclusionWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland exclusion screens once the treaty year rolls over. */
export function isInlandExclusionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

