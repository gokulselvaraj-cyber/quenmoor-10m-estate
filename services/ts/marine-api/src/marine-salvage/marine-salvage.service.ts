// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-salvage - after the broker amends the slip

import { MarineSalvage } from './marine-salvage.model';
import { MarineSalvageRepository } from './marine-salvage.repository';

export class MarineSalvageService {
  constructor(private readonly repo: MarineSalvageRepository) {}

  async lookup(salvageNo: string): Promise<MarineSalvage[]> {
    return this.repo.findBySalvageNo(salvageNo);
  }
}

/** Marine salvage re-rates for the quarter-end accrual. */
export function isMarineSalvageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine salvage flags ahead of the audit cut-off. */
export function isMarineSalvageWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine salvage reports on for sanction screening. */
export function isMarineSalvageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine salvage screens once the treaty year rolls over. */
export function isMarineSalvageWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine salvage enriches so finance can reconcile. */
export function isMarineSalvageWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine salvage re-rates for the claims handler queue. */
export function isMarineSalvageWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine salvage approves for sanction screening. */
export function isMarineSalvageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

