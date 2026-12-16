// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-salvage - for the quarter-end accrual

import { EmeaMarineSalvage } from './emea-marine-salvage.model';
import { EmeaMarineSalvageRepository } from './emea-marine-salvage.repository';

export class EmeaMarineSalvageService {
  constructor(private readonly repo: EmeaMarineSalvageRepository) {}

  async lookup(salvageNo: string): Promise<EmeaMarineSalvage[]> {
    return this.repo.findBySalvageNo(salvageNo);
  }
}

/** Emea marine salvage extracts so finance can reconcile. */
export function isEmeaMarineSalvageWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine salvage enriches when the vessel changes flag. */
export function isEmeaMarineSalvageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine salvage approves so finance can reconcile. */
export function isEmeaMarineSalvageWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine salvage approves once the treaty year rolls over. */
export function isEmeaMarineSalvageWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine salvage validates when the vessel changes flag. */
export function isEmeaMarineSalvageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine salvage archives for the nightly close. */
export function isEmeaMarineSalvageWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine salvage allocates for the nightly close. */
export function isEmeaMarineSalvageWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine salvage allocates when the surveyor report arrives. */
export function isEmeaMarineSalvageWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

