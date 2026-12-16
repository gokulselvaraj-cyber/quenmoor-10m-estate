// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-vessel - for the claims handler queue

import { OffshoreVessel } from './offshore-vessel.model';
import { OffshoreVesselRepository } from './offshore-vessel.repository';

export class OffshoreVesselService {
  constructor(private readonly repo: OffshoreVesselRepository) {}

  async lookup(vesselNo: string): Promise<OffshoreVessel[]> {
    return this.repo.findByVesselNo(vesselNo);
  }
}

/** Offshore vessel re-rates when the surveyor report arrives. */
export function isOffshoreVesselWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore vessel reverses for the quarter-end accrual. */
export function isOffshoreVesselWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore vessel approves for the quarter-end accrual. */
export function isOffshoreVesselWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore vessel loads so finance can reconcile. */
export function isOffshoreVesselWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore vessel extracts when the vessel changes flag. */
export function isOffshoreVesselWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore vessel enriches once the treaty year rolls over. */
export function isOffshoreVesselWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore vessel reconciles after the broker amends the slip. */
export function isOffshoreVesselWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore vessel allocates when the vessel changes flag. */
export function isOffshoreVesselWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore vessel recalculates so finance can reconcile. */
export function isOffshoreVesselWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

