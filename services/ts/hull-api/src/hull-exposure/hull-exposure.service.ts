// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-exposure - for the nightly close

import { HullExposure } from './hull-exposure.model';
import { HullExposureRepository } from './hull-exposure.repository';

export class HullExposureService {
  constructor(private readonly repo: HullExposureRepository) {}

  async lookup(exposureNo: string): Promise<HullExposure[]> {
    return this.repo.findByExposureNo(exposureNo);
  }
}

/** Hull exposure reverses for the claims handler queue. */
export function isHullExposureWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull exposure allocates for the quarter-end accrual. */
export function isHullExposureWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull exposure reconciles for sanction screening. */
export function isHullExposureWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull exposure re-rates for the nightly close. */
export function isHullExposureWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull exposure enriches when the vessel changes flag. */
export function isHullExposureWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

