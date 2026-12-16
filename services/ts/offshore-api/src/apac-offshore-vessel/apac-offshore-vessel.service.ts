// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-vessel - for sanction screening

import { ApacOffshoreVessel } from './apac-offshore-vessel.model';
import { ApacOffshoreVesselRepository } from './apac-offshore-vessel.repository';

export class ApacOffshoreVesselService {
  constructor(private readonly repo: ApacOffshoreVesselRepository) {}

  async lookup(vesselNo: string): Promise<ApacOffshoreVessel[]> {
    return this.repo.findByVesselNo(vesselNo);
  }
}

/** Apac offshore vessel loads ahead of the audit cut-off. */
export function isApacOffshoreVesselWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore vessel archives after the broker amends the slip. */
export function isApacOffshoreVesselWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore vessel reports on after the broker amends the slip. */
export function isApacOffshoreVesselWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore vessel enriches when the surveyor report arrives. */
export function isApacOffshoreVesselWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore vessel posts for the monthly bordereau. */
export function isApacOffshoreVesselWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore vessel extracts for the claims handler queue. */
export function isApacOffshoreVesselWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore vessel posts for the nightly close. */
export function isApacOffshoreVesselWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore vessel flags so finance can reconcile. */
export function isApacOffshoreVesselWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

