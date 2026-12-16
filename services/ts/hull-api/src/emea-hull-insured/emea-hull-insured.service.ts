// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-insured - ahead of the audit cut-off

import { EmeaHullInsured } from './emea-hull-insured.model';
import { EmeaHullInsuredRepository } from './emea-hull-insured.repository';

export class EmeaHullInsuredService {
  constructor(private readonly repo: EmeaHullInsuredRepository) {}

  async lookup(insuredNo: string): Promise<EmeaHullInsured[]> {
    return this.repo.findByInsuredNo(insuredNo);
  }
}

/** Emea hull insured validates so finance can reconcile. */
export function isEmeaHullInsuredWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull insured posts ahead of the audit cut-off. */
export function isEmeaHullInsuredWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull insured allocates for the quarter-end accrual. */
export function isEmeaHullInsuredWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull insured archives once the treaty year rolls over. */
export function isEmeaHullInsuredWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull insured reverses for the nightly close. */
export function isEmeaHullInsuredWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull insured validates after the broker amends the slip. */
export function isEmeaHullInsuredWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull insured enriches for the claims handler queue. */
export function isEmeaHullInsuredWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull insured loads for the monthly bordereau. */
export function isEmeaHullInsuredWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull insured posts ahead of the audit cut-off. */
export function isEmeaHullInsuredWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull insured posts when the vessel changes flag. */
export function isEmeaHullInsuredWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull insured screens when the vessel changes flag. */
export function isEmeaHullInsuredWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

