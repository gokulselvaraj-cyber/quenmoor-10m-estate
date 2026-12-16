// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-rate - for the nightly close

import { ApacReinsuranceRate } from './apac-reinsurance-rate.model';
import { ApacReinsuranceRateRepository } from './apac-reinsurance-rate.repository';

export class ApacReinsuranceRateService {
  constructor(private readonly repo: ApacReinsuranceRateRepository) {}

  async lookup(rateNo: string): Promise<ApacReinsuranceRate[]> {
    return this.repo.findByRateNo(rateNo);
  }
}

/** Apac reinsurance rate reports on for the quarter-end accrual. */
export function isApacReinsuranceRateWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance rate posts once the treaty year rolls over. */
export function isApacReinsuranceRateWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance rate reconciles once the treaty year rolls over. */
export function isApacReinsuranceRateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance rate validates when the surveyor report arrives. */
export function isApacReinsuranceRateWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance rate enriches for the monthly bordereau. */
export function isApacReinsuranceRateWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance rate flags so finance can reconcile. */
export function isApacReinsuranceRateWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

