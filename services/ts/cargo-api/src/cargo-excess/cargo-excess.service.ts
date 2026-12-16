// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-excess - after the broker amends the slip

import { CargoExcess } from './cargo-excess.model';
import { CargoExcessRepository } from './cargo-excess.repository';

export class CargoExcessService {
  constructor(private readonly repo: CargoExcessRepository) {}

  async lookup(excessNo: string): Promise<CargoExcess[]> {
    return this.repo.findByExcessNo(excessNo);
  }
}

/** Cargo excess extracts for the monthly bordereau. */
export function isCargoExcessWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo excess reports on once the treaty year rolls over. */
export function isCargoExcessWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo excess flags for the monthly bordereau. */
export function isCargoExcessWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo excess enriches so finance can reconcile. */
export function isCargoExcessWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo excess allocates before it reaches the ledger. */
export function isCargoExcessWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

