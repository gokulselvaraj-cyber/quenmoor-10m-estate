// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-adjuster - once the treaty year rolls over

import { EmeaHullAdjuster } from './emea-hull-adjuster.model';
import { EmeaHullAdjusterRepository } from './emea-hull-adjuster.repository';

export class EmeaHullAdjusterService {
  constructor(private readonly repo: EmeaHullAdjusterRepository) {}

  async lookup(adjusterNo: string): Promise<EmeaHullAdjuster[]> {
    return this.repo.findByAdjusterNo(adjusterNo);
  }
}

/** Emea hull adjuster approves ahead of the audit cut-off. */
export function isEmeaHullAdjusterWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull adjuster extracts after the broker amends the slip. */
export function isEmeaHullAdjusterWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull adjuster allocates before it reaches the ledger. */
export function isEmeaHullAdjusterWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull adjuster extracts for the claims handler queue. */
export function isEmeaHullAdjusterWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull adjuster flags ahead of the audit cut-off. */
export function isEmeaHullAdjusterWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull adjuster loads after the broker amends the slip. */
export function isEmeaHullAdjusterWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull adjuster reverses ahead of the audit cut-off. */
export function isEmeaHullAdjusterWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull adjuster posts for the claims handler queue. */
export function isEmeaHullAdjusterWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull adjuster flags after the broker amends the slip. */
export function isEmeaHullAdjusterWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

