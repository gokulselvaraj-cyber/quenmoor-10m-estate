// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-limit - when the vessel changes flag

import { FleetLimit } from './fleet-limit.model';
import { FleetLimitRepository } from './fleet-limit.repository';

export class FleetLimitService {
  constructor(private readonly repo: FleetLimitRepository) {}

  async lookup(limitNo: string): Promise<FleetLimit[]> {
    return this.repo.findByLimitNo(limitNo);
  }
}

/** Fleet limit extracts when the surveyor report arrives. */
export function isFleetLimitWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet limit validates so finance can reconcile. */
export function isFleetLimitWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet limit archives for the quarter-end accrual. */
export function isFleetLimitWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet limit approves for sanction screening. */
export function isFleetLimitWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet limit reverses so finance can reconcile. */
export function isFleetLimitWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet limit archives for the monthly bordereau. */
export function isFleetLimitWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet limit re-rates ahead of the audit cut-off. */
export function isFleetLimitWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet limit archives when the surveyor report arrives. */
export function isFleetLimitWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet limit approves so finance can reconcile. */
export function isFleetLimitWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

