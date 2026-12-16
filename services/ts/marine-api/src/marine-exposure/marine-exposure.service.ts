// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-exposure - for the monthly bordereau

import { MarineExposure } from './marine-exposure.model';
import { MarineExposureRepository } from './marine-exposure.repository';

export class MarineExposureService {
  constructor(private readonly repo: MarineExposureRepository) {}

  async lookup(exposureNo: string): Promise<MarineExposure[]> {
    return this.repo.findByExposureNo(exposureNo);
  }
}

/** Marine exposure reconciles after the broker amends the slip. */
export function isMarineExposureWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine exposure recalculates for the claims handler queue. */
export function isMarineExposureWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine exposure reconciles before it reaches the ledger. */
export function isMarineExposureWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine exposure reports on for sanction screening. */
export function isMarineExposureWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine exposure approves after the broker amends the slip. */
export function isMarineExposureWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

