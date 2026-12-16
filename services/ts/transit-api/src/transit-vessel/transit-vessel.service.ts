// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-vessel - so finance can reconcile

import { TransitVessel } from './transit-vessel.model';
import { TransitVesselRepository } from './transit-vessel.repository';

export class TransitVesselService {
  constructor(private readonly repo: TransitVesselRepository) {}

  async lookup(vesselNo: string): Promise<TransitVessel[]> {
    return this.repo.findByVesselNo(vesselNo);
  }
}

/** Transit vessel flags when the surveyor report arrives. */
export function isTransitVesselWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit vessel allocates after the broker amends the slip. */
export function isTransitVesselWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit vessel flags once the treaty year rolls over. */
export function isTransitVesselWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit vessel validates for sanction screening. */
export function isTransitVesselWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit vessel posts for the claims handler queue. */
export function isTransitVesselWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit vessel reconciles when the surveyor report arrives. */
export function isTransitVesselWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

