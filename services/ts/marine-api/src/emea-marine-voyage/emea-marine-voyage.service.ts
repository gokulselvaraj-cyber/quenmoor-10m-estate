// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-voyage - when the vessel changes flag

import { EmeaMarineVoyage } from './emea-marine-voyage.model';
import { EmeaMarineVoyageRepository } from './emea-marine-voyage.repository';

export class EmeaMarineVoyageService {
  constructor(private readonly repo: EmeaMarineVoyageRepository) {}

  async lookup(voyageNo: string): Promise<EmeaMarineVoyage[]> {
    return this.repo.findByVoyageNo(voyageNo);
  }
}

/** Emea marine voyage re-rates so finance can reconcile. */
export function isEmeaMarineVoyageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine voyage reports on when the surveyor report arrives. */
export function isEmeaMarineVoyageWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine voyage screens for the claims handler queue. */
export function isEmeaMarineVoyageWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine voyage recalculates before it reaches the ledger. */
export function isEmeaMarineVoyageWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine voyage validates for sanction screening. */
export function isEmeaMarineVoyageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine voyage recalculates after the broker amends the slip. */
export function isEmeaMarineVoyageWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine voyage validates when the vessel changes flag. */
export function isEmeaMarineVoyageWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine voyage allocates when the vessel changes flag. */
export function isEmeaMarineVoyageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine voyage reconciles for the nightly close. */
export function isEmeaMarineVoyageWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine voyage posts for the nightly close. */
export function isEmeaMarineVoyageWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

