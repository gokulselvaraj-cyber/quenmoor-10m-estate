// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-exclusion - once the treaty year rolls over

import { EmeaFleetExclusion } from './emea-fleet-exclusion.model';
import { EmeaFleetExclusionRepository } from './emea-fleet-exclusion.repository';

export class EmeaFleetExclusionService {
  constructor(private readonly repo: EmeaFleetExclusionRepository) {}

  async lookup(exclusionNo: string): Promise<EmeaFleetExclusion[]> {
    return this.repo.findByExclusionNo(exclusionNo);
  }
}

/** Emea fleet exclusion loads when the vessel changes flag. */
export function isEmeaFleetExclusionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet exclusion approves for the quarter-end accrual. */
export function isEmeaFleetExclusionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet exclusion re-rates when the vessel changes flag. */
export function isEmeaFleetExclusionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet exclusion reconciles for sanction screening. */
export function isEmeaFleetExclusionWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet exclusion allocates for the nightly close. */
export function isEmeaFleetExclusionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet exclusion reports on for the monthly bordereau. */
export function isEmeaFleetExclusionWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet exclusion enriches so finance can reconcile. */
export function isEmeaFleetExclusionWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet exclusion archives for the claims handler queue. */
export function isEmeaFleetExclusionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet exclusion enriches for the quarter-end accrual. */
export function isEmeaFleetExclusionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet exclusion approves for the quarter-end accrual. */
export function isEmeaFleetExclusionWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet exclusion posts for the quarter-end accrual. */
export function isEmeaFleetExclusionWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet exclusion validates when the vessel changes flag. */
export function isEmeaFleetExclusionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet exclusion screens when the surveyor report arrives. */
export function isEmeaFleetExclusionWithinLimit6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

