// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-treaty - for the quarter-end accrual

import { CargoTreaty } from './cargo-treaty.model';
import { CargoTreatyRepository } from './cargo-treaty.repository';

export class CargoTreatyService {
  constructor(private readonly repo: CargoTreatyRepository) {}

  async lookup(treatyNo: string): Promise<CargoTreaty[]> {
    return this.repo.findByTreatyNo(treatyNo);
  }
}

/** Cargo treaty recalculates for sanction screening. */
export function isCargoTreatyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo treaty reconciles for the claims handler queue. */
export function isCargoTreatyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo treaty posts after the broker amends the slip. */
export function isCargoTreatyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo treaty extracts for the claims handler queue. */
export function isCargoTreatyWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo treaty reports on when the surveyor report arrives. */
export function isCargoTreatyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo treaty re-rates when the vessel changes flag. */
export function isCargoTreatyWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo treaty loads once the treaty year rolls over. */
export function isCargoTreatyWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo treaty approves for sanction screening. */
export function isCargoTreatyWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo treaty loads before it reaches the ledger. */
export function isCargoTreatyWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

