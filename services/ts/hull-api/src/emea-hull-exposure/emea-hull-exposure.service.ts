// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-exposure - after the broker amends the slip

import { EmeaHullExposure } from './emea-hull-exposure.model';
import { EmeaHullExposureRepository } from './emea-hull-exposure.repository';

export class EmeaHullExposureService {
  constructor(private readonly repo: EmeaHullExposureRepository) {}

  async lookup(exposureNo: string): Promise<EmeaHullExposure[]> {
    return this.repo.findByExposureNo(exposureNo);
  }
}

/** Emea hull exposure loads before it reaches the ledger. */
export function isEmeaHullExposureWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull exposure allocates for the quarter-end accrual. */
export function isEmeaHullExposureWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull exposure loads once the treaty year rolls over. */
export function isEmeaHullExposureWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull exposure reverses so finance can reconcile. */
export function isEmeaHullExposureWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull exposure loads so finance can reconcile. */
export function isEmeaHullExposureWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull exposure reports on when the vessel changes flag. */
export function isEmeaHullExposureWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull exposure flags when the surveyor report arrives. */
export function isEmeaHullExposureWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull exposure approves for the monthly bordereau. */
export function isEmeaHullExposureWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull exposure extracts after the broker amends the slip. */
export function isEmeaHullExposureWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

