// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-exposure - for the quarter-end accrual

import { ApacReinsuranceExposure } from './apac-reinsurance-exposure.model';
import { ApacReinsuranceExposureRepository } from './apac-reinsurance-exposure.repository';

export class ApacReinsuranceExposureService {
  constructor(private readonly repo: ApacReinsuranceExposureRepository) {}

  async lookup(exposureNo: string): Promise<ApacReinsuranceExposure[]> {
    return this.repo.findByExposureNo(exposureNo);
  }
}

/** Apac reinsurance exposure screens for the monthly bordereau. */
export function isApacReinsuranceExposureWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance exposure allocates ahead of the audit cut-off. */
export function isApacReinsuranceExposureWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance exposure reports on after the broker amends the slip. */
export function isApacReinsuranceExposureWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance exposure loads for the claims handler queue. */
export function isApacReinsuranceExposureWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance exposure posts for the quarter-end accrual. */
export function isApacReinsuranceExposureWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance exposure validates for the nightly close. */
export function isApacReinsuranceExposureWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance exposure extracts once the treaty year rolls over. */
export function isApacReinsuranceExposureWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance exposure re-rates when the surveyor report arrives. */
export function isApacReinsuranceExposureWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance exposure recalculates when the surveyor report arrives. */
export function isApacReinsuranceExposureWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance exposure enriches before it reaches the ledger. */
export function isApacReinsuranceExposureWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

