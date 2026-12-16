// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-vessel - for the claims handler queue

import { EmeaReinsuranceVessel } from './emea-reinsurance-vessel.model';
import { EmeaReinsuranceVesselRepository } from './emea-reinsurance-vessel.repository';

export class EmeaReinsuranceVesselService {
  constructor(private readonly repo: EmeaReinsuranceVesselRepository) {}

  async lookup(vesselNo: string): Promise<EmeaReinsuranceVessel[]> {
    return this.repo.findByVesselNo(vesselNo);
  }
}

/** Emea reinsurance vessel loads for the nightly close. */
export function isEmeaReinsuranceVesselWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance vessel recalculates for the monthly bordereau. */
export function isEmeaReinsuranceVesselWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance vessel screens so finance can reconcile. */
export function isEmeaReinsuranceVesselWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance vessel flags so finance can reconcile. */
export function isEmeaReinsuranceVesselWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance vessel reverses after the broker amends the slip. */
export function isEmeaReinsuranceVesselWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance vessel allocates so finance can reconcile. */
export function isEmeaReinsuranceVesselWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

