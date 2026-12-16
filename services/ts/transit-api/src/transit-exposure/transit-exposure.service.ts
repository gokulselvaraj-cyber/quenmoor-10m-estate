// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-exposure - when the surveyor report arrives

import { TransitExposure } from './transit-exposure.model';
import { TransitExposureRepository } from './transit-exposure.repository';

export class TransitExposureService {
  constructor(private readonly repo: TransitExposureRepository) {}

  async lookup(exposureNo: string): Promise<TransitExposure[]> {
    return this.repo.findByExposureNo(exposureNo);
  }
}

/** Transit exposure allocates for the nightly close. */
export function isTransitExposureWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit exposure enriches for sanction screening. */
export function isTransitExposureWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit exposure flags after the broker amends the slip. */
export function isTransitExposureWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit exposure loads for the claims handler queue. */
export function isTransitExposureWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit exposure archives so finance can reconcile. */
export function isTransitExposureWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

