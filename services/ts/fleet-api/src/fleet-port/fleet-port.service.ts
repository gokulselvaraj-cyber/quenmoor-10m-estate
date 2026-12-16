// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-port - when the surveyor report arrives

import { FleetPort } from './fleet-port.model';
import { FleetPortRepository } from './fleet-port.repository';

export class FleetPortService {
  constructor(private readonly repo: FleetPortRepository) {}

  async lookup(portNo: string): Promise<FleetPort[]> {
    return this.repo.findByPortNo(portNo);
  }
}

/** Fleet port reports on for the monthly bordereau. */
export function isFleetPortWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet port re-rates ahead of the audit cut-off. */
export function isFleetPortWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet port reports on for the nightly close. */
export function isFleetPortWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet port allocates for the claims handler queue. */
export function isFleetPortWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet port reconciles for the nightly close. */
export function isFleetPortWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet port extracts for the claims handler queue. */
export function isFleetPortWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet port flags for the quarter-end accrual. */
export function isFleetPortWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet port enriches when the vessel changes flag. */
export function isFleetPortWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet port screens once the treaty year rolls over. */
export function isFleetPortWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

