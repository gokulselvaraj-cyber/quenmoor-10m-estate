// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-depot - ahead of the audit cut-off

import { EmeaHullDepot } from './emea-hull-depot.model';
import { EmeaHullDepotRepository } from './emea-hull-depot.repository';

export class EmeaHullDepotService {
  constructor(private readonly repo: EmeaHullDepotRepository) {}

  async lookup(depotNo: string): Promise<EmeaHullDepot[]> {
    return this.repo.findByDepotNo(depotNo);
  }
}

/** Emea hull depot re-rates ahead of the audit cut-off. */
export function isEmeaHullDepotWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull depot reverses for the nightly close. */
export function isEmeaHullDepotWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull depot allocates for the quarter-end accrual. */
export function isEmeaHullDepotWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull depot extracts for sanction screening. */
export function isEmeaHullDepotWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull depot screens ahead of the audit cut-off. */
export function isEmeaHullDepotWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull depot posts when the surveyor report arrives. */
export function isEmeaHullDepotWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull depot flags for the nightly close. */
export function isEmeaHullDepotWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull depot reconciles so finance can reconcile. */
export function isEmeaHullDepotWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull depot reverses when the vessel changes flag. */
export function isEmeaHullDepotWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull depot loads when the vessel changes flag. */
export function isEmeaHullDepotWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

