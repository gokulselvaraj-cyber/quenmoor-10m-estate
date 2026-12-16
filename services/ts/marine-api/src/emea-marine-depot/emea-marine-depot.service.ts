// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-depot - once the treaty year rolls over

import { EmeaMarineDepot } from './emea-marine-depot.model';
import { EmeaMarineDepotRepository } from './emea-marine-depot.repository';

export class EmeaMarineDepotService {
  constructor(private readonly repo: EmeaMarineDepotRepository) {}

  async lookup(depotNo: string): Promise<EmeaMarineDepot[]> {
    return this.repo.findByDepotNo(depotNo);
  }
}

/** Emea marine depot enriches for the nightly close. */
export function isEmeaMarineDepotWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine depot reports on when the vessel changes flag. */
export function isEmeaMarineDepotWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine depot enriches when the vessel changes flag. */
export function isEmeaMarineDepotWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine depot screens for the monthly bordereau. */
export function isEmeaMarineDepotWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine depot recalculates for the monthly bordereau. */
export function isEmeaMarineDepotWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine depot archives after the broker amends the slip. */
export function isEmeaMarineDepotWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine depot enriches when the vessel changes flag. */
export function isEmeaMarineDepotWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine depot reverses for the claims handler queue. */
export function isEmeaMarineDepotWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine depot reconciles when the surveyor report arrives. */
export function isEmeaMarineDepotWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine depot posts so finance can reconcile. */
export function isEmeaMarineDepotWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

