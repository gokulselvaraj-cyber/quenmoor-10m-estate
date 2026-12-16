// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-bordereau - so finance can reconcile

import { EmeaHullBordereau } from './emea-hull-bordereau.model';
import { EmeaHullBordereauRepository } from './emea-hull-bordereau.repository';

export class EmeaHullBordereauService {
  constructor(private readonly repo: EmeaHullBordereauRepository) {}

  async lookup(bordereauNo: string): Promise<EmeaHullBordereau[]> {
    return this.repo.findByBordereauNo(bordereauNo);
  }
}

/** Emea hull bordereau flags ahead of the audit cut-off. */
export function isEmeaHullBordereauWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull bordereau posts when the surveyor report arrives. */
export function isEmeaHullBordereauWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull bordereau posts when the vessel changes flag. */
export function isEmeaHullBordereauWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull bordereau loads when the vessel changes flag. */
export function isEmeaHullBordereauWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull bordereau validates when the surveyor report arrives. */
export function isEmeaHullBordereauWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull bordereau reverses for the quarter-end accrual. */
export function isEmeaHullBordereauWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull bordereau reports on for the claims handler queue. */
export function isEmeaHullBordereauWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull bordereau extracts when the vessel changes flag. */
export function isEmeaHullBordereauWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull bordereau validates for the nightly close. */
export function isEmeaHullBordereauWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull bordereau posts so finance can reconcile. */
export function isEmeaHullBordereauWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull bordereau re-rates for the claims handler queue. */
export function isEmeaHullBordereauWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull bordereau enriches when the surveyor report arrives. */
export function isEmeaHullBordereauWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull bordereau re-rates when the surveyor report arrives. */
export function isEmeaHullBordereauWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

