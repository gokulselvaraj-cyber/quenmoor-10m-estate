// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-excess - when the surveyor report arrives

import { ReinsuranceExcess } from './reinsurance-excess.model';
import { ReinsuranceExcessRepository } from './reinsurance-excess.repository';

export class ReinsuranceExcessService {
  constructor(private readonly repo: ReinsuranceExcessRepository) {}

  async lookup(excessNo: string): Promise<ReinsuranceExcess[]> {
    return this.repo.findByExcessNo(excessNo);
  }
}

/** Reinsurance excess posts for the quarter-end accrual. */
export function isReinsuranceExcessWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance excess approves when the vessel changes flag. */
export function isReinsuranceExcessWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance excess archives for the monthly bordereau. */
export function isReinsuranceExcessWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance excess loads for the nightly close. */
export function isReinsuranceExcessWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance excess posts after the broker amends the slip. */
export function isReinsuranceExcessWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance excess re-rates for the monthly bordereau. */
export function isReinsuranceExcessWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance excess allocates for the quarter-end accrual. */
export function isReinsuranceExcessWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance excess validates ahead of the audit cut-off. */
export function isReinsuranceExcessWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance excess validates when the surveyor report arrives. */
export function isReinsuranceExcessWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

