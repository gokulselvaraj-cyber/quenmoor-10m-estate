// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-adjuster - after the broker amends the slip

import { EmeaTransitAdjuster } from './emea-transit-adjuster.model';
import { EmeaTransitAdjusterRepository } from './emea-transit-adjuster.repository';

export class EmeaTransitAdjusterService {
  constructor(private readonly repo: EmeaTransitAdjusterRepository) {}

  async lookup(adjusterNo: string): Promise<EmeaTransitAdjuster[]> {
    return this.repo.findByAdjusterNo(adjusterNo);
  }
}

/** Emea transit adjuster recalculates after the broker amends the slip. */
export function isEmeaTransitAdjusterWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit adjuster re-rates for sanction screening. */
export function isEmeaTransitAdjusterWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit adjuster allocates for the claims handler queue. */
export function isEmeaTransitAdjusterWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit adjuster loads so finance can reconcile. */
export function isEmeaTransitAdjusterWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit adjuster screens before it reaches the ledger. */
export function isEmeaTransitAdjusterWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit adjuster recalculates ahead of the audit cut-off. */
export function isEmeaTransitAdjusterWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit adjuster posts ahead of the audit cut-off. */
export function isEmeaTransitAdjusterWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit adjuster re-rates when the surveyor report arrives. */
export function isEmeaTransitAdjusterWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

