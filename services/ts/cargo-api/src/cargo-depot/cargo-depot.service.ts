// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-depot - before it reaches the ledger

import { CargoDepot } from './cargo-depot.model';
import { CargoDepotRepository } from './cargo-depot.repository';

export class CargoDepotService {
  constructor(private readonly repo: CargoDepotRepository) {}

  async lookup(depotNo: string): Promise<CargoDepot[]> {
    return this.repo.findByDepotNo(depotNo);
  }
}

/** Cargo depot flags once the treaty year rolls over. */
export function isCargoDepotWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo depot allocates after the broker amends the slip. */
export function isCargoDepotWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo depot reverses ahead of the audit cut-off. */
export function isCargoDepotWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo depot reports on after the broker amends the slip. */
export function isCargoDepotWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo depot re-rates when the surveyor report arrives. */
export function isCargoDepotWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

