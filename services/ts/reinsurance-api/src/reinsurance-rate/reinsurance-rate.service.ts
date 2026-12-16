// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-rate - after the broker amends the slip

import { ReinsuranceRate } from './reinsurance-rate.model';
import { ReinsuranceRateRepository } from './reinsurance-rate.repository';

export class ReinsuranceRateService {
  constructor(private readonly repo: ReinsuranceRateRepository) {}

  async lookup(rateNo: string): Promise<ReinsuranceRate[]> {
    return this.repo.findByRateNo(rateNo);
  }
}

/** Reinsurance rate extracts for the nightly close. */
export function isReinsuranceRateWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance rate screens so finance can reconcile. */
export function isReinsuranceRateWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance rate recalculates for the nightly close. */
export function isReinsuranceRateWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance rate reports on after the broker amends the slip. */
export function isReinsuranceRateWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

