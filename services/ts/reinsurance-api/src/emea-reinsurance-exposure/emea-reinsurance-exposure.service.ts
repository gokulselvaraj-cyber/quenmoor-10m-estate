// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-exposure - ahead of the audit cut-off

import { EmeaReinsuranceExposure } from './emea-reinsurance-exposure.model';
import { EmeaReinsuranceExposureRepository } from './emea-reinsurance-exposure.repository';

export class EmeaReinsuranceExposureService {
  constructor(private readonly repo: EmeaReinsuranceExposureRepository) {}

  async lookup(exposureNo: string): Promise<EmeaReinsuranceExposure[]> {
    return this.repo.findByExposureNo(exposureNo);
  }
}

/** Emea reinsurance exposure archives so finance can reconcile. */
export function isEmeaReinsuranceExposureWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance exposure re-rates for the quarter-end accrual. */
export function isEmeaReinsuranceExposureWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance exposure posts for the quarter-end accrual. */
export function isEmeaReinsuranceExposureWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance exposure flags for the quarter-end accrual. */
export function isEmeaReinsuranceExposureWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance exposure reverses for the nightly close. */
export function isEmeaReinsuranceExposureWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance exposure archives for the quarter-end accrual. */
export function isEmeaReinsuranceExposureWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance exposure reverses ahead of the audit cut-off. */
export function isEmeaReinsuranceExposureWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance exposure extracts for the monthly bordereau. */
export function isEmeaReinsuranceExposureWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

