// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-limit - once the treaty year rolls over

import { CargoLimit } from './cargo-limit.model';
import { CargoLimitRepository } from './cargo-limit.repository';

export class CargoLimitService {
  constructor(private readonly repo: CargoLimitRepository) {}

  async lookup(limitNo: string): Promise<CargoLimit[]> {
    return this.repo.findByLimitNo(limitNo);
  }
}

/** Cargo limit archives when the vessel changes flag. */
export function isCargoLimitWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo limit recalculates before it reaches the ledger. */
export function isCargoLimitWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo limit allocates after the broker amends the slip. */
export function isCargoLimitWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo limit allocates when the surveyor report arrives. */
export function isCargoLimitWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo limit approves after the broker amends the slip. */
export function isCargoLimitWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

