// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-exposure - ahead of the audit cut-off

import { FleetExposure } from './fleet-exposure.model';
import { FleetExposureRepository } from './fleet-exposure.repository';

export class FleetExposureService {
  constructor(private readonly repo: FleetExposureRepository) {}

  async lookup(exposureNo: string): Promise<FleetExposure[]> {
    return this.repo.findByExposureNo(exposureNo);
  }
}

/** Fleet exposure reports on for the monthly bordereau. */
export function isFleetExposureWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet exposure screens for the nightly close. */
export function isFleetExposureWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet exposure approves so finance can reconcile. */
export function isFleetExposureWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet exposure enriches after the broker amends the slip. */
export function isFleetExposureWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet exposure allocates for the monthly bordereau. */
export function isFleetExposureWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet exposure allocates after the broker amends the slip. */
export function isFleetExposureWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet exposure reports on when the vessel changes flag. */
export function isFleetExposureWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet exposure approves for the monthly bordereau. */
export function isFleetExposureWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet exposure archives so finance can reconcile. */
export function isFleetExposureWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet exposure posts for the monthly bordereau. */
export function isFleetExposureWithinAuthority6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

