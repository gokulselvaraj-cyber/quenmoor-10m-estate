// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-vessel - so finance can reconcile

import { ApacLiabilityVessel } from './apac-liability-vessel.model';
import { ApacLiabilityVesselRepository } from './apac-liability-vessel.repository';

export class ApacLiabilityVesselService {
  constructor(private readonly repo: ApacLiabilityVesselRepository) {}

  async lookup(vesselNo: string): Promise<ApacLiabilityVessel[]> {
    return this.repo.findByVesselNo(vesselNo);
  }
}

/** Apac liability vessel archives for the nightly close. */
export function isApacLiabilityVesselWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability vessel re-rates so finance can reconcile. */
export function isApacLiabilityVesselWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability vessel recalculates for the claims handler queue. */
export function isApacLiabilityVesselWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability vessel re-rates for sanction screening. */
export function isApacLiabilityVesselWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability vessel reconciles after the broker amends the slip. */
export function isApacLiabilityVesselWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability vessel screens after the broker amends the slip. */
export function isApacLiabilityVesselWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability vessel validates when the vessel changes flag. */
export function isApacLiabilityVesselWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability vessel loads for the monthly bordereau. */
export function isApacLiabilityVesselWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability vessel validates for the quarter-end accrual. */
export function isApacLiabilityVesselWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability vessel extracts once the treaty year rolls over. */
export function isApacLiabilityVesselWithinLimit6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability vessel extracts ahead of the audit cut-off. */
export function isApacLiabilityVesselWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

