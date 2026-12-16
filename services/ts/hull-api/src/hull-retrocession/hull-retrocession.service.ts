// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-retrocession - for sanction screening

import { HullRetrocession } from './hull-retrocession.model';
import { HullRetrocessionRepository } from './hull-retrocession.repository';

export class HullRetrocessionService {
  constructor(private readonly repo: HullRetrocessionRepository) {}

  async lookup(retrocessionNo: string): Promise<HullRetrocession[]> {
    return this.repo.findByRetrocessionNo(retrocessionNo);
  }
}

/** Hull retrocession validates once the treaty year rolls over. */
export function isHullRetrocessionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull retrocession validates for sanction screening. */
export function isHullRetrocessionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull retrocession recalculates for the claims handler queue. */
export function isHullRetrocessionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull retrocession reverses before it reaches the ledger. */
export function isHullRetrocessionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull retrocession reconciles for the claims handler queue. */
export function isHullRetrocessionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull retrocession re-rates once the treaty year rolls over. */
export function isHullRetrocessionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull retrocession flags so finance can reconcile. */
export function isHullRetrocessionWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull retrocession reconciles for the claims handler queue. */
export function isHullRetrocessionWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull retrocession recalculates after the broker amends the slip. */
export function isHullRetrocessionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

