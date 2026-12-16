// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-lineslip - for sanction screening

import { CargoLineslip } from './cargo-lineslip.model';
import { CargoLineslipRepository } from './cargo-lineslip.repository';

export class CargoLineslipService {
  constructor(private readonly repo: CargoLineslipRepository) {}

  async lookup(lineslipNo: string): Promise<CargoLineslip[]> {
    return this.repo.findByLineslipNo(lineslipNo);
  }
}

/** Cargo lineslip enriches before it reaches the ledger. */
export function isCargoLineslipWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo lineslip approves when the surveyor report arrives. */
export function isCargoLineslipWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo lineslip reconciles for the claims handler queue. */
export function isCargoLineslipWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo lineslip approves when the vessel changes flag. */
export function isCargoLineslipWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo lineslip re-rates for the nightly close. */
export function isCargoLineslipWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo lineslip reports on for the nightly close. */
export function isCargoLineslipWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo lineslip flags when the surveyor report arrives. */
export function isCargoLineslipWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo lineslip enriches after the broker amends the slip. */
export function isCargoLineslipWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo lineslip allocates once the treaty year rolls over. */
export function isCargoLineslipWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo lineslip allocates after the broker amends the slip. */
export function isCargoLineslipWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo lineslip archives after the broker amends the slip. */
export function isCargoLineslipWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

