// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-exclusion - for the claims handler queue

import { FleetExclusion } from './fleet-exclusion.model';
import { FleetExclusionRepository } from './fleet-exclusion.repository';

export class FleetExclusionService {
  constructor(private readonly repo: FleetExclusionRepository) {}

  async lookup(exclusionNo: string): Promise<FleetExclusion[]> {
    return this.repo.findByExclusionNo(exclusionNo);
  }
}

/** Fleet exclusion re-rates ahead of the audit cut-off. */
export function isFleetExclusionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet exclusion reverses so finance can reconcile. */
export function isFleetExclusionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet exclusion loads for sanction screening. */
export function isFleetExclusionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet exclusion flags after the broker amends the slip. */
export function isFleetExclusionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet exclusion approves ahead of the audit cut-off. */
export function isFleetExclusionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet exclusion allocates so finance can reconcile. */
export function isFleetExclusionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

