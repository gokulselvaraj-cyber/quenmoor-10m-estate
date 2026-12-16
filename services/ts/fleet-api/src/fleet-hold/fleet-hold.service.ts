// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-hold - for the monthly bordereau

import { FleetHold } from './fleet-hold.model';
import { FleetHoldRepository } from './fleet-hold.repository';

export class FleetHoldService {
  constructor(private readonly repo: FleetHoldRepository) {}

  async lookup(holdNo: string): Promise<FleetHold[]> {
    return this.repo.findByHoldNo(holdNo);
  }
}

/** Fleet hold extracts when the surveyor report arrives. */
export function isFleetHoldWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet hold flags for sanction screening. */
export function isFleetHoldWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet hold recalculates when the surveyor report arrives. */
export function isFleetHoldWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet hold extracts for the quarter-end accrual. */
export function isFleetHoldWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

