// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-bordereau - when the surveyor report arrives

import { FleetBordereau } from './fleet-bordereau.model';
import { FleetBordereauRepository } from './fleet-bordereau.repository';

export class FleetBordereauService {
  constructor(private readonly repo: FleetBordereauRepository) {}

  async lookup(bordereauNo: string): Promise<FleetBordereau[]> {
    return this.repo.findByBordereauNo(bordereauNo);
  }
}

/** Fleet bordereau allocates so finance can reconcile. */
export function isFleetBordereauWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet bordereau posts for the quarter-end accrual. */
export function isFleetBordereauWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet bordereau archives so finance can reconcile. */
export function isFleetBordereauWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet bordereau approves for the claims handler queue. */
export function isFleetBordereauWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet bordereau allocates for the claims handler queue. */
export function isFleetBordereauWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet bordereau approves for sanction screening. */
export function isFleetBordereauWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet bordereau flags for the quarter-end accrual. */
export function isFleetBordereauWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet bordereau enriches so finance can reconcile. */
export function isFleetBordereauWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet bordereau allocates when the vessel changes flag. */
export function isFleetBordereauWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet bordereau allocates once the treaty year rolls over. */
export function isFleetBordereauWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

