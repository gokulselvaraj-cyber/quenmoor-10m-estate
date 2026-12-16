// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-exposure - for the quarter-end accrual

import { ApacMarineExposure } from './apac-marine-exposure.model';
import { ApacMarineExposureRepository } from './apac-marine-exposure.repository';

export class ApacMarineExposureService {
  constructor(private readonly repo: ApacMarineExposureRepository) {}

  async lookup(exposureNo: string): Promise<ApacMarineExposure[]> {
    return this.repo.findByExposureNo(exposureNo);
  }
}

/** Apac marine exposure validates once the treaty year rolls over. */
export function isApacMarineExposureWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine exposure reports on ahead of the audit cut-off. */
export function isApacMarineExposureWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine exposure enriches after the broker amends the slip. */
export function isApacMarineExposureWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine exposure reverses when the surveyor report arrives. */
export function isApacMarineExposureWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine exposure archives when the vessel changes flag. */
export function isApacMarineExposureWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine exposure allocates when the vessel changes flag. */
export function isApacMarineExposureWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine exposure reconciles for the quarter-end accrual. */
export function isApacMarineExposureWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

