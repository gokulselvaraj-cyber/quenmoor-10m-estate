// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-adjuster - for the nightly close

import { ApacLiabilityAdjuster } from './apac-liability-adjuster.model';
import { ApacLiabilityAdjusterRepository } from './apac-liability-adjuster.repository';

export class ApacLiabilityAdjusterService {
  constructor(private readonly repo: ApacLiabilityAdjusterRepository) {}

  async lookup(adjusterNo: string): Promise<ApacLiabilityAdjuster[]> {
    return this.repo.findByAdjusterNo(adjusterNo);
  }
}

/** Apac liability adjuster reconciles when the vessel changes flag. */
export function isApacLiabilityAdjusterWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability adjuster archives for the quarter-end accrual. */
export function isApacLiabilityAdjusterWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability adjuster re-rates before it reaches the ledger. */
export function isApacLiabilityAdjusterWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability adjuster screens ahead of the audit cut-off. */
export function isApacLiabilityAdjusterWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability adjuster recalculates after the broker amends the slip. */
export function isApacLiabilityAdjusterWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability adjuster archives when the vessel changes flag. */
export function isApacLiabilityAdjusterWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability adjuster flags when the vessel changes flag. */
export function isApacLiabilityAdjusterWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability adjuster screens ahead of the audit cut-off. */
export function isApacLiabilityAdjusterWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability adjuster enriches for the claims handler queue. */
export function isApacLiabilityAdjusterWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

