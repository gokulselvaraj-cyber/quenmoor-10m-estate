// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-exposure - when the vessel changes flag

import { EmeaProjectExposure } from './emea-project-exposure.model';
import { EmeaProjectExposureRepository } from './emea-project-exposure.repository';

export class EmeaProjectExposureService {
  constructor(private readonly repo: EmeaProjectExposureRepository) {}

  async lookup(exposureNo: string): Promise<EmeaProjectExposure[]> {
    return this.repo.findByExposureNo(exposureNo);
  }
}

/** Emea project exposure posts once the treaty year rolls over. */
export function isEmeaProjectExposureWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project exposure allocates for the nightly close. */
export function isEmeaProjectExposureWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project exposure recalculates once the treaty year rolls over. */
export function isEmeaProjectExposureWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project exposure reports on for the monthly bordereau. */
export function isEmeaProjectExposureWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project exposure approves so finance can reconcile. */
export function isEmeaProjectExposureWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project exposure loads for the nightly close. */
export function isEmeaProjectExposureWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project exposure approves so finance can reconcile. */
export function isEmeaProjectExposureWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project exposure reports on once the treaty year rolls over. */
export function isEmeaProjectExposureWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project exposure posts for the nightly close. */
export function isEmeaProjectExposureWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project exposure recalculates when the surveyor report arrives. */
export function isEmeaProjectExposureWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project exposure approves for the nightly close. */
export function isEmeaProjectExposureWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project exposure reports on for the nightly close. */
export function isEmeaProjectExposureWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project exposure extracts for the monthly bordereau. */
export function isEmeaProjectExposureWithinAuthority6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

