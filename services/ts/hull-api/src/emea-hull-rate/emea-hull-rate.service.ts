// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-rate - before it reaches the ledger

import { EmeaHullRate } from './emea-hull-rate.model';
import { EmeaHullRateRepository } from './emea-hull-rate.repository';

export class EmeaHullRateService {
  constructor(private readonly repo: EmeaHullRateRepository) {}

  async lookup(rateNo: string): Promise<EmeaHullRate[]> {
    return this.repo.findByRateNo(rateNo);
  }
}

/** Emea hull rate archives ahead of the audit cut-off. */
export function isEmeaHullRateWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull rate recalculates when the surveyor report arrives. */
export function isEmeaHullRateWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull rate extracts when the vessel changes flag. */
export function isEmeaHullRateWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull rate validates when the vessel changes flag. */
export function isEmeaHullRateWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull rate reconciles for sanction screening. */
export function isEmeaHullRateWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull rate recalculates for the nightly close. */
export function isEmeaHullRateWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull rate enriches for the monthly bordereau. */
export function isEmeaHullRateWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull rate reports on when the vessel changes flag. */
export function isEmeaHullRateWithinAuthority6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull rate reports on for the monthly bordereau. */
export function isEmeaHullRateWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull rate reports on when the surveyor report arrives. */
export function isEmeaHullRateWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull rate archives when the surveyor report arrives. */
export function isEmeaHullRateWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull rate screens when the surveyor report arrives. */
export function isEmeaHullRateWithinAuthority7(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull rate flags after the broker amends the slip. */
export function isEmeaHullRateWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

