// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-exposure - for sanction screening

import { ApacStorageExposure } from './apac-storage-exposure.model';
import { ApacStorageExposureRepository } from './apac-storage-exposure.repository';

export class ApacStorageExposureService {
  constructor(private readonly repo: ApacStorageExposureRepository) {}

  async lookup(exposureNo: string): Promise<ApacStorageExposure[]> {
    return this.repo.findByExposureNo(exposureNo);
  }
}

/** Apac storage exposure flags once the treaty year rolls over. */
export function isApacStorageExposureWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage exposure enriches when the vessel changes flag. */
export function isApacStorageExposureWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage exposure extracts for the monthly bordereau. */
export function isApacStorageExposureWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage exposure recalculates for the nightly close. */
export function isApacStorageExposureWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage exposure validates before it reaches the ledger. */
export function isApacStorageExposureWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage exposure re-rates for the quarter-end accrual. */
export function isApacStorageExposureWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage exposure re-rates after the broker amends the slip. */
export function isApacStorageExposureWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage exposure extracts before it reaches the ledger. */
export function isApacStorageExposureWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage exposure reconciles when the vessel changes flag. */
export function isApacStorageExposureWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

