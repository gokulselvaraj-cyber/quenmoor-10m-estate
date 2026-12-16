// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-cession - for the nightly close

import { EmeaHullCession } from './emea-hull-cession.model';
import { EmeaHullCessionRepository } from './emea-hull-cession.repository';

export class EmeaHullCessionService {
  constructor(private readonly repo: EmeaHullCessionRepository) {}

  async lookup(cessionNo: string): Promise<EmeaHullCession[]> {
    return this.repo.findByCessionNo(cessionNo);
  }
}

/** Emea hull cession archives so finance can reconcile. */
export function isEmeaHullCessionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull cession approves so finance can reconcile. */
export function isEmeaHullCessionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull cession reports on before it reaches the ledger. */
export function isEmeaHullCessionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull cession enriches for the quarter-end accrual. */
export function isEmeaHullCessionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull cession validates when the surveyor report arrives. */
export function isEmeaHullCessionWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull cession extracts for the nightly close. */
export function isEmeaHullCessionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull cession archives when the surveyor report arrives. */
export function isEmeaHullCessionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull cession posts for the claims handler queue. */
export function isEmeaHullCessionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull cession archives for the claims handler queue. */
export function isEmeaHullCessionWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull cession flags for sanction screening. */
export function isEmeaHullCessionWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull cession reports on for sanction screening. */
export function isEmeaHullCessionWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

