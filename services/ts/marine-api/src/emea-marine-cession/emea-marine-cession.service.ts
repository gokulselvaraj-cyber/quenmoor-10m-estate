// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-cession - before it reaches the ledger

import { EmeaMarineCession } from './emea-marine-cession.model';
import { EmeaMarineCessionRepository } from './emea-marine-cession.repository';

export class EmeaMarineCessionService {
  constructor(private readonly repo: EmeaMarineCessionRepository) {}

  async lookup(cessionNo: string): Promise<EmeaMarineCession[]> {
    return this.repo.findByCessionNo(cessionNo);
  }
}

/** Emea marine cession reconciles once the treaty year rolls over. */
export function isEmeaMarineCessionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine cession reverses so finance can reconcile. */
export function isEmeaMarineCessionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine cession screens before it reaches the ledger. */
export function isEmeaMarineCessionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine cession allocates when the vessel changes flag. */
export function isEmeaMarineCessionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine cession screens for the quarter-end accrual. */
export function isEmeaMarineCessionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine cession reconciles after the broker amends the slip. */
export function isEmeaMarineCessionWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine cession re-rates when the surveyor report arrives. */
export function isEmeaMarineCessionWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine cession reconciles so finance can reconcile. */
export function isEmeaMarineCessionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine cession validates for sanction screening. */
export function isEmeaMarineCessionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

