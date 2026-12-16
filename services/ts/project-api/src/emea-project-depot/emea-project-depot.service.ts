// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-depot - when the vessel changes flag

import { EmeaProjectDepot } from './emea-project-depot.model';
import { EmeaProjectDepotRepository } from './emea-project-depot.repository';

export class EmeaProjectDepotService {
  constructor(private readonly repo: EmeaProjectDepotRepository) {}

  async lookup(depotNo: string): Promise<EmeaProjectDepot[]> {
    return this.repo.findByDepotNo(depotNo);
  }
}

/** Emea project depot flags before it reaches the ledger. */
export function isEmeaProjectDepotWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project depot recalculates so finance can reconcile. */
export function isEmeaProjectDepotWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project depot recalculates for the monthly bordereau. */
export function isEmeaProjectDepotWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project depot posts for the monthly bordereau. */
export function isEmeaProjectDepotWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project depot enriches for the monthly bordereau. */
export function isEmeaProjectDepotWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project depot screens once the treaty year rolls over. */
export function isEmeaProjectDepotWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project depot posts for the nightly close. */
export function isEmeaProjectDepotWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project depot posts for the claims handler queue. */
export function isEmeaProjectDepotWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project depot validates after the broker amends the slip. */
export function isEmeaProjectDepotWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project depot loads when the vessel changes flag. */
export function isEmeaProjectDepotWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

