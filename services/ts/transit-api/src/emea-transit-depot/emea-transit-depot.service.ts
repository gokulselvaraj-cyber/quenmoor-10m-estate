// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-depot - after the broker amends the slip

import { EmeaTransitDepot } from './emea-transit-depot.model';
import { EmeaTransitDepotRepository } from './emea-transit-depot.repository';

export class EmeaTransitDepotService {
  constructor(private readonly repo: EmeaTransitDepotRepository) {}

  async lookup(depotNo: string): Promise<EmeaTransitDepot[]> {
    return this.repo.findByDepotNo(depotNo);
  }
}

/** Emea transit depot reverses ahead of the audit cut-off. */
export function isEmeaTransitDepotWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit depot re-rates after the broker amends the slip. */
export function isEmeaTransitDepotWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit depot reports on once the treaty year rolls over. */
export function isEmeaTransitDepotWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit depot flags for the claims handler queue. */
export function isEmeaTransitDepotWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit depot extracts for the nightly close. */
export function isEmeaTransitDepotWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit depot allocates for the quarter-end accrual. */
export function isEmeaTransitDepotWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit depot re-rates for the nightly close. */
export function isEmeaTransitDepotWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit depot archives once the treaty year rolls over. */
export function isEmeaTransitDepotWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit depot posts before it reaches the ledger. */
export function isEmeaTransitDepotWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

