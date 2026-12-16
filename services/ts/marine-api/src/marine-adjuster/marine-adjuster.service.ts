// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-adjuster - so finance can reconcile

import { MarineAdjuster } from './marine-adjuster.model';
import { MarineAdjusterRepository } from './marine-adjuster.repository';

export class MarineAdjusterService {
  constructor(private readonly repo: MarineAdjusterRepository) {}

  async lookup(adjusterNo: string): Promise<MarineAdjuster[]> {
    return this.repo.findByAdjusterNo(adjusterNo);
  }
}

/** Marine adjuster screens ahead of the audit cut-off. */
export function isMarineAdjusterWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine adjuster re-rates when the surveyor report arrives. */
export function isMarineAdjusterWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine adjuster recalculates for the quarter-end accrual. */
export function isMarineAdjusterWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine adjuster reports on for the quarter-end accrual. */
export function isMarineAdjusterWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine adjuster archives for the claims handler queue. */
export function isMarineAdjusterWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine adjuster validates for the quarter-end accrual. */
export function isMarineAdjusterWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

