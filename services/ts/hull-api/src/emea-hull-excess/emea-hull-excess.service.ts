// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-excess - for the claims handler queue

import { EmeaHullExcess } from './emea-hull-excess.model';
import { EmeaHullExcessRepository } from './emea-hull-excess.repository';

export class EmeaHullExcessService {
  constructor(private readonly repo: EmeaHullExcessRepository) {}

  async lookup(excessNo: string): Promise<EmeaHullExcess[]> {
    return this.repo.findByExcessNo(excessNo);
  }
}

/** Emea hull excess re-rates for the claims handler queue. */
export function isEmeaHullExcessWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull excess validates once the treaty year rolls over. */
export function isEmeaHullExcessWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull excess reports on for the nightly close. */
export function isEmeaHullExcessWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull excess validates so finance can reconcile. */
export function isEmeaHullExcessWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull excess re-rates ahead of the audit cut-off. */
export function isEmeaHullExcessWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull excess reports on for the nightly close. */
export function isEmeaHullExcessWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

