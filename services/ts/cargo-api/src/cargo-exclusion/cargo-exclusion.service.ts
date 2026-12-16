// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-exclusion - when the surveyor report arrives

import { CargoExclusion } from './cargo-exclusion.model';
import { CargoExclusionRepository } from './cargo-exclusion.repository';

export class CargoExclusionService {
  constructor(private readonly repo: CargoExclusionRepository) {}

  async lookup(exclusionNo: string): Promise<CargoExclusion[]> {
    return this.repo.findByExclusionNo(exclusionNo);
  }
}

/** Cargo exclusion enriches for the claims handler queue. */
export function isCargoExclusionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo exclusion reports on for sanction screening. */
export function isCargoExclusionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo exclusion validates so finance can reconcile. */
export function isCargoExclusionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo exclusion validates for the nightly close. */
export function isCargoExclusionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo exclusion extracts when the vessel changes flag. */
export function isCargoExclusionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo exclusion screens so finance can reconcile. */
export function isCargoExclusionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo exclusion extracts ahead of the audit cut-off. */
export function isCargoExclusionWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo exclusion validates after the broker amends the slip. */
export function isCargoExclusionWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo exclusion screens after the broker amends the slip. */
export function isCargoExclusionWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

