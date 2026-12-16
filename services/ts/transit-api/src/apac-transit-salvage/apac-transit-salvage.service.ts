// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-salvage - for the nightly close

import { ApacTransitSalvage } from './apac-transit-salvage.model';
import { ApacTransitSalvageRepository } from './apac-transit-salvage.repository';

export class ApacTransitSalvageService {
  constructor(private readonly repo: ApacTransitSalvageRepository) {}

  async lookup(salvageNo: string): Promise<ApacTransitSalvage[]> {
    return this.repo.findBySalvageNo(salvageNo);
  }
}

/** Apac transit salvage flags when the vessel changes flag. */
export function isApacTransitSalvageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit salvage reconciles so finance can reconcile. */
export function isApacTransitSalvageWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit salvage recalculates when the vessel changes flag. */
export function isApacTransitSalvageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit salvage enriches before it reaches the ledger. */
export function isApacTransitSalvageWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit salvage re-rates before it reaches the ledger. */
export function isApacTransitSalvageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit salvage flags ahead of the audit cut-off. */
export function isApacTransitSalvageWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit salvage flags ahead of the audit cut-off. */
export function isApacTransitSalvageWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit salvage allocates before it reaches the ledger. */
export function isApacTransitSalvageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit salvage reverses after the broker amends the slip. */
export function isApacTransitSalvageWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit salvage re-rates so finance can reconcile. */
export function isApacTransitSalvageWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit salvage enriches for the nightly close. */
export function isApacTransitSalvageWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit salvage reports on when the surveyor report arrives. */
export function isApacTransitSalvageWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

