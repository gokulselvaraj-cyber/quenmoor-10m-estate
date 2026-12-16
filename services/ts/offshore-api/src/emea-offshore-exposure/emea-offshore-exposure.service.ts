// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-exposure - when the vessel changes flag

import { EmeaOffshoreExposure } from './emea-offshore-exposure.model';
import { EmeaOffshoreExposureRepository } from './emea-offshore-exposure.repository';

export class EmeaOffshoreExposureService {
  constructor(private readonly repo: EmeaOffshoreExposureRepository) {}

  async lookup(exposureNo: string): Promise<EmeaOffshoreExposure[]> {
    return this.repo.findByExposureNo(exposureNo);
  }
}

/** Emea offshore exposure archives so finance can reconcile. */
export function isEmeaOffshoreExposureWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore exposure loads so finance can reconcile. */
export function isEmeaOffshoreExposureWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore exposure enriches for the quarter-end accrual. */
export function isEmeaOffshoreExposureWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore exposure archives after the broker amends the slip. */
export function isEmeaOffshoreExposureWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore exposure archives so finance can reconcile. */
export function isEmeaOffshoreExposureWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore exposure posts before it reaches the ledger. */
export function isEmeaOffshoreExposureWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

