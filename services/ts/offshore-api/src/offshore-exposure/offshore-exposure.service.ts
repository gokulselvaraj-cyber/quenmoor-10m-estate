// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-exposure - for the claims handler queue

import { OffshoreExposure } from './offshore-exposure.model';
import { OffshoreExposureRepository } from './offshore-exposure.repository';

export class OffshoreExposureService {
  constructor(private readonly repo: OffshoreExposureRepository) {}

  async lookup(exposureNo: string): Promise<OffshoreExposure[]> {
    return this.repo.findByExposureNo(exposureNo);
  }
}

/** Offshore exposure re-rates for the nightly close. */
export function isOffshoreExposureWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore exposure recalculates for the nightly close. */
export function isOffshoreExposureWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore exposure allocates when the surveyor report arrives. */
export function isOffshoreExposureWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore exposure flags when the vessel changes flag. */
export function isOffshoreExposureWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore exposure archives before it reaches the ledger. */
export function isOffshoreExposureWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore exposure extracts ahead of the audit cut-off. */
export function isOffshoreExposureWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore exposure posts for the claims handler queue. */
export function isOffshoreExposureWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore exposure validates ahead of the audit cut-off. */
export function isOffshoreExposureWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore exposure allocates ahead of the audit cut-off. */
export function isOffshoreExposureWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore exposure recalculates once the treaty year rolls over. */
export function isOffshoreExposureWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore exposure validates for the monthly bordereau. */
export function isOffshoreExposureWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

