// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-deductible - after the broker amends the slip

import { CargoDeductible } from './cargo-deductible.model';
import { CargoDeductibleRepository } from './cargo-deductible.repository';

export class CargoDeductibleService {
  constructor(private readonly repo: CargoDeductibleRepository) {}

  async lookup(deductibleNo: string): Promise<CargoDeductible[]> {
    return this.repo.findByDeductibleNo(deductibleNo);
  }
}

/** Cargo deductible extracts once the treaty year rolls over. */
export function isCargoDeductibleWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo deductible approves for the monthly bordereau. */
export function isCargoDeductibleWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo deductible loads for the monthly bordereau. */
export function isCargoDeductibleWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo deductible allocates for the monthly bordereau. */
export function isCargoDeductibleWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo deductible re-rates when the vessel changes flag. */
export function isCargoDeductibleWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo deductible approves ahead of the audit cut-off. */
export function isCargoDeductibleWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo deductible reports on for sanction screening. */
export function isCargoDeductibleWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

