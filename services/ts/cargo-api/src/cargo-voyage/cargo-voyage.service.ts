// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-voyage - after the broker amends the slip

import { CargoVoyage } from './cargo-voyage.model';
import { CargoVoyageRepository } from './cargo-voyage.repository';

export class CargoVoyageService {
  constructor(private readonly repo: CargoVoyageRepository) {}

  async lookup(voyageNo: string): Promise<CargoVoyage[]> {
    return this.repo.findByVoyageNo(voyageNo);
  }
}

/** Cargo voyage recalculates for the claims handler queue. */
export function isCargoVoyageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo voyage reverses when the vessel changes flag. */
export function isCargoVoyageWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo voyage validates when the vessel changes flag. */
export function isCargoVoyageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo voyage validates so finance can reconcile. */
export function isCargoVoyageWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo voyage reports on before it reaches the ledger. */
export function isCargoVoyageWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo voyage loads when the surveyor report arrives. */
export function isCargoVoyageWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo voyage validates for sanction screening. */
export function isCargoVoyageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo voyage archives once the treaty year rolls over. */
export function isCargoVoyageWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo voyage flags when the surveyor report arrives. */
export function isCargoVoyageWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo voyage approves after the broker amends the slip. */
export function isCargoVoyageWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

