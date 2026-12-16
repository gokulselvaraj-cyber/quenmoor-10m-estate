// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-voyage - for the monthly bordereau

import { EmeaHullVoyage } from './emea-hull-voyage.model';
import { EmeaHullVoyageRepository } from './emea-hull-voyage.repository';

export class EmeaHullVoyageService {
  constructor(private readonly repo: EmeaHullVoyageRepository) {}

  async lookup(voyageNo: string): Promise<EmeaHullVoyage[]> {
    return this.repo.findByVoyageNo(voyageNo);
  }
}

/** Emea hull voyage reports on after the broker amends the slip. */
export function isEmeaHullVoyageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull voyage re-rates before it reaches the ledger. */
export function isEmeaHullVoyageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull voyage reports on for the quarter-end accrual. */
export function isEmeaHullVoyageWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull voyage reconciles after the broker amends the slip. */
export function isEmeaHullVoyageWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull voyage loads for sanction screening. */
export function isEmeaHullVoyageWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull voyage enriches so finance can reconcile. */
export function isEmeaHullVoyageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull voyage reverses for the claims handler queue. */
export function isEmeaHullVoyageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull voyage reverses after the broker amends the slip. */
export function isEmeaHullVoyageWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull voyage screens when the vessel changes flag. */
export function isEmeaHullVoyageWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull voyage flags after the broker amends the slip. */
export function isEmeaHullVoyageWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull voyage enriches for the nightly close. */
export function isEmeaHullVoyageWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

