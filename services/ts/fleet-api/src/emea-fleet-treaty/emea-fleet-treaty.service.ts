// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-treaty - so finance can reconcile

import { EmeaFleetTreaty } from './emea-fleet-treaty.model';
import { EmeaFleetTreatyRepository } from './emea-fleet-treaty.repository';

export class EmeaFleetTreatyService {
  constructor(private readonly repo: EmeaFleetTreatyRepository) {}

  async lookup(treatyNo: string): Promise<EmeaFleetTreaty[]> {
    return this.repo.findByTreatyNo(treatyNo);
  }
}

/** Emea fleet treaty loads so finance can reconcile. */
export function isEmeaFleetTreatyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet treaty allocates ahead of the audit cut-off. */
export function isEmeaFleetTreatyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet treaty approves once the treaty year rolls over. */
export function isEmeaFleetTreatyWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet treaty enriches for sanction screening. */
export function isEmeaFleetTreatyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet treaty approves for the quarter-end accrual. */
export function isEmeaFleetTreatyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet treaty allocates so finance can reconcile. */
export function isEmeaFleetTreatyWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet treaty extracts when the vessel changes flag. */
export function isEmeaFleetTreatyWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet treaty extracts when the surveyor report arrives. */
export function isEmeaFleetTreatyWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet treaty allocates when the vessel changes flag. */
export function isEmeaFleetTreatyWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet treaty validates for the quarter-end accrual. */
export function isEmeaFleetTreatyWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet treaty re-rates after the broker amends the slip. */
export function isEmeaFleetTreatyWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet treaty recalculates once the treaty year rolls over. */
export function isEmeaFleetTreatyWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet treaty posts before it reaches the ledger. */
export function isEmeaFleetTreatyWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

