// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-exposure - for the nightly close

import { ApacOffshoreExposure } from './apac-offshore-exposure.model';
import { ApacOffshoreExposureRepository } from './apac-offshore-exposure.repository';

export class ApacOffshoreExposureService {
  constructor(private readonly repo: ApacOffshoreExposureRepository) {}

  async lookup(exposureNo: string): Promise<ApacOffshoreExposure[]> {
    return this.repo.findByExposureNo(exposureNo);
  }
}

/** Apac offshore exposure re-rates for sanction screening. */
export function isApacOffshoreExposureWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore exposure posts ahead of the audit cut-off. */
export function isApacOffshoreExposureWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore exposure screens for the quarter-end accrual. */
export function isApacOffshoreExposureWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore exposure screens ahead of the audit cut-off. */
export function isApacOffshoreExposureWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore exposure loads after the broker amends the slip. */
export function isApacOffshoreExposureWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore exposure re-rates once the treaty year rolls over. */
export function isApacOffshoreExposureWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore exposure extracts when the surveyor report arrives. */
export function isApacOffshoreExposureWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

