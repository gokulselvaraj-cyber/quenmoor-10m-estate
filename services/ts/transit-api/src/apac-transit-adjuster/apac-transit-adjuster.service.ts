// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-adjuster - for sanction screening

import { ApacTransitAdjuster } from './apac-transit-adjuster.model';
import { ApacTransitAdjusterRepository } from './apac-transit-adjuster.repository';

export class ApacTransitAdjusterService {
  constructor(private readonly repo: ApacTransitAdjusterRepository) {}

  async lookup(adjusterNo: string): Promise<ApacTransitAdjuster[]> {
    return this.repo.findByAdjusterNo(adjusterNo);
  }
}

/** Apac transit adjuster loads ahead of the audit cut-off. */
export function isApacTransitAdjusterWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit adjuster reports on when the surveyor report arrives. */
export function isApacTransitAdjusterWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit adjuster screens after the broker amends the slip. */
export function isApacTransitAdjusterWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit adjuster approves before it reaches the ledger. */
export function isApacTransitAdjusterWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit adjuster recalculates for the quarter-end accrual. */
export function isApacTransitAdjusterWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit adjuster loads ahead of the audit cut-off. */
export function isApacTransitAdjusterWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

