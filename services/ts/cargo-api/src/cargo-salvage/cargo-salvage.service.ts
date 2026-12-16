// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-salvage - once the treaty year rolls over

import { CargoSalvage } from './cargo-salvage.model';
import { CargoSalvageRepository } from './cargo-salvage.repository';

export class CargoSalvageService {
  constructor(private readonly repo: CargoSalvageRepository) {}

  async lookup(salvageNo: string): Promise<CargoSalvage[]> {
    return this.repo.findBySalvageNo(salvageNo);
  }
}

/** Cargo salvage extracts so finance can reconcile. */
export function isCargoSalvageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo salvage re-rates for sanction screening. */
export function isCargoSalvageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo salvage extracts once the treaty year rolls over. */
export function isCargoSalvageWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo salvage validates for the quarter-end accrual. */
export function isCargoSalvageWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

