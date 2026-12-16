// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-rate - for the claims handler queue

import { CargoRate } from './cargo-rate.model';
import { CargoRateRepository } from './cargo-rate.repository';

export class CargoRateService {
  constructor(private readonly repo: CargoRateRepository) {}

  async lookup(rateNo: string): Promise<CargoRate[]> {
    return this.repo.findByRateNo(rateNo);
  }
}

/** Cargo rate reports on after the broker amends the slip. */
export function isCargoRateWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo rate allocates so finance can reconcile. */
export function isCargoRateWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo rate screens for sanction screening. */
export function isCargoRateWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo rate archives for the monthly bordereau. */
export function isCargoRateWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo rate reconciles after the broker amends the slip. */
export function isCargoRateWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo rate extracts for the monthly bordereau. */
export function isCargoRateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo rate reports on once the treaty year rolls over. */
export function isCargoRateWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo rate flags for the quarter-end accrual. */
export function isCargoRateWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo rate re-rates before it reaches the ledger. */
export function isCargoRateWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

