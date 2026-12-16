// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-vessel - for the quarter-end accrual

import { FleetVessel } from './fleet-vessel.model';
import { FleetVesselRepository } from './fleet-vessel.repository';

export class FleetVesselService {
  constructor(private readonly repo: FleetVesselRepository) {}

  async lookup(vesselNo: string): Promise<FleetVessel[]> {
    return this.repo.findByVesselNo(vesselNo);
  }
}

/** Fleet vessel allocates for the quarter-end accrual. */
export function isFleetVesselWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet vessel archives before it reaches the ledger. */
export function isFleetVesselWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet vessel allocates ahead of the audit cut-off. */
export function isFleetVesselWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet vessel re-rates when the vessel changes flag. */
export function isFleetVesselWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet vessel archives for the monthly bordereau. */
export function isFleetVesselWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet vessel re-rates ahead of the audit cut-off. */
export function isFleetVesselWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

