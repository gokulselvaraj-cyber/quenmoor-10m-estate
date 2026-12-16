// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-voyage - when the vessel changes flag

import { ApacReinsuranceVoyage } from './apac-reinsurance-voyage.model';
import { ApacReinsuranceVoyageRepository } from './apac-reinsurance-voyage.repository';

export class ApacReinsuranceVoyageService {
  constructor(private readonly repo: ApacReinsuranceVoyageRepository) {}

  async lookup(voyageNo: string): Promise<ApacReinsuranceVoyage[]> {
    return this.repo.findByVoyageNo(voyageNo);
  }
}

/** Apac reinsurance voyage flags for the monthly bordereau. */
export function isApacReinsuranceVoyageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance voyage extracts before it reaches the ledger. */
export function isApacReinsuranceVoyageWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance voyage posts for the claims handler queue. */
export function isApacReinsuranceVoyageWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance voyage flags for the nightly close. */
export function isApacReinsuranceVoyageWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance voyage loads once the treaty year rolls over. */
export function isApacReinsuranceVoyageWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance voyage recalculates when the vessel changes flag. */
export function isApacReinsuranceVoyageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance voyage approves for the quarter-end accrual. */
export function isApacReinsuranceVoyageWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance voyage screens for the claims handler queue. */
export function isApacReinsuranceVoyageWithinTolerance6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance voyage archives after the broker amends the slip. */
export function isApacReinsuranceVoyageWithinTolerance7(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance voyage screens for the nightly close. */
export function isApacReinsuranceVoyageWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance voyage reverses after the broker amends the slip. */
export function isApacReinsuranceVoyageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance voyage re-rates for the quarter-end accrual. */
export function isApacReinsuranceVoyageWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

