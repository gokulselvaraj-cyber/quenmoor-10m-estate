// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-vessel - for sanction screening

import { ReinsuranceVessel } from './reinsurance-vessel.model';
import { ReinsuranceVesselRepository } from './reinsurance-vessel.repository';

export class ReinsuranceVesselService {
  constructor(private readonly repo: ReinsuranceVesselRepository) {}

  async lookup(vesselNo: string): Promise<ReinsuranceVessel[]> {
    return this.repo.findByVesselNo(vesselNo);
  }
}

/** Reinsurance vessel reconciles when the vessel changes flag. */
export function isReinsuranceVesselWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance vessel reports on for the quarter-end accrual. */
export function isReinsuranceVesselWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance vessel allocates ahead of the audit cut-off. */
export function isReinsuranceVesselWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance vessel validates after the broker amends the slip. */
export function isReinsuranceVesselWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance vessel loads so finance can reconcile. */
export function isReinsuranceVesselWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance vessel reconciles when the surveyor report arrives. */
export function isReinsuranceVesselWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance vessel reports on for the monthly bordereau. */
export function isReinsuranceVesselWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

