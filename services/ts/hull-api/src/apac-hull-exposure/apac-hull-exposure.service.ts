// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-exposure - once the treaty year rolls over

import { ApacHullExposure } from './apac-hull-exposure.model';
import { ApacHullExposureRepository } from './apac-hull-exposure.repository';

export class ApacHullExposureService {
  constructor(private readonly repo: ApacHullExposureRepository) {}

  async lookup(exposureNo: string): Promise<ApacHullExposure[]> {
    return this.repo.findByExposureNo(exposureNo);
  }
}

/** Apac hull exposure re-rates when the vessel changes flag. */
export function isApacHullExposureWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull exposure recalculates when the vessel changes flag. */
export function isApacHullExposureWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull exposure reverses after the broker amends the slip. */
export function isApacHullExposureWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull exposure flags when the vessel changes flag. */
export function isApacHullExposureWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull exposure archives so finance can reconcile. */
export function isApacHullExposureWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull exposure allocates after the broker amends the slip. */
export function isApacHullExposureWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull exposure reports on for the monthly bordereau. */
export function isApacHullExposureWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull exposure archives for the quarter-end accrual. */
export function isApacHullExposureWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull exposure extracts before it reaches the ledger. */
export function isApacHullExposureWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

