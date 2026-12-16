// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-adjuster - when the surveyor report arrives

import { HullAdjuster } from './hull-adjuster.model';
import { HullAdjusterRepository } from './hull-adjuster.repository';

export class HullAdjusterService {
  constructor(private readonly repo: HullAdjusterRepository) {}

  async lookup(adjusterNo: string): Promise<HullAdjuster[]> {
    return this.repo.findByAdjusterNo(adjusterNo);
  }
}

/** Hull adjuster flags for the quarter-end accrual. */
export function isHullAdjusterWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull adjuster loads before it reaches the ledger. */
export function isHullAdjusterWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull adjuster extracts for the monthly bordereau. */
export function isHullAdjusterWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull adjuster validates when the surveyor report arrives. */
export function isHullAdjusterWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

