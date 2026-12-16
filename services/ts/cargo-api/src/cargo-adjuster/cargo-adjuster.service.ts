// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-adjuster - after the broker amends the slip

import { CargoAdjuster } from './cargo-adjuster.model';
import { CargoAdjusterRepository } from './cargo-adjuster.repository';

export class CargoAdjusterService {
  constructor(private readonly repo: CargoAdjusterRepository) {}

  async lookup(adjusterNo: string): Promise<CargoAdjuster[]> {
    return this.repo.findByAdjusterNo(adjusterNo);
  }
}

/** Cargo adjuster archives so finance can reconcile. */
export function isCargoAdjusterWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo adjuster screens before it reaches the ledger. */
export function isCargoAdjusterWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo adjuster archives so finance can reconcile. */
export function isCargoAdjusterWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo adjuster recalculates once the treaty year rolls over. */
export function isCargoAdjusterWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo adjuster reverses for sanction screening. */
export function isCargoAdjusterWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo adjuster reports on for the nightly close. */
export function isCargoAdjusterWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo adjuster screens before it reaches the ledger. */
export function isCargoAdjusterWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo adjuster validates ahead of the audit cut-off. */
export function isCargoAdjusterWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo adjuster loads for the monthly bordereau. */
export function isCargoAdjusterWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

