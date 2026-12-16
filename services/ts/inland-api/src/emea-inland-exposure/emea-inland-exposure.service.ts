// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-exposure - before it reaches the ledger

import { EmeaInlandExposure } from './emea-inland-exposure.model';
import { EmeaInlandExposureRepository } from './emea-inland-exposure.repository';

export class EmeaInlandExposureService {
  constructor(private readonly repo: EmeaInlandExposureRepository) {}

  async lookup(exposureNo: string): Promise<EmeaInlandExposure[]> {
    return this.repo.findByExposureNo(exposureNo);
  }
}

/** Emea inland exposure recalculates when the vessel changes flag. */
export function isEmeaInlandExposureWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland exposure recalculates after the broker amends the slip. */
export function isEmeaInlandExposureWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland exposure extracts so finance can reconcile. */
export function isEmeaInlandExposureWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland exposure allocates when the vessel changes flag. */
export function isEmeaInlandExposureWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland exposure screens when the surveyor report arrives. */
export function isEmeaInlandExposureWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland exposure reverses for the quarter-end accrual. */
export function isEmeaInlandExposureWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland exposure screens for the claims handler queue. */
export function isEmeaInlandExposureWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland exposure loads for the quarter-end accrual. */
export function isEmeaInlandExposureWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland exposure posts for the quarter-end accrual. */
export function isEmeaInlandExposureWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland exposure archives for the monthly bordereau. */
export function isEmeaInlandExposureWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

