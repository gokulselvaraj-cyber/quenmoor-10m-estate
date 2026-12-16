// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-depot - once the treaty year rolls over

import { EmeaBrokerDepot } from './emea-broker-depot.model';
import { EmeaBrokerDepotRepository } from './emea-broker-depot.repository';

export class EmeaBrokerDepotService {
  constructor(private readonly repo: EmeaBrokerDepotRepository) {}

  async lookup(depotNo: string): Promise<EmeaBrokerDepot[]> {
    return this.repo.findByDepotNo(depotNo);
  }
}

/** Emea broker depot flags for the nightly close. */
export function isEmeaBrokerDepotWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker depot flags after the broker amends the slip. */
export function isEmeaBrokerDepotWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker depot approves before it reaches the ledger. */
export function isEmeaBrokerDepotWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker depot posts when the vessel changes flag. */
export function isEmeaBrokerDepotWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker depot posts when the surveyor report arrives. */
export function isEmeaBrokerDepotWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker depot validates ahead of the audit cut-off. */
export function isEmeaBrokerDepotWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker depot re-rates after the broker amends the slip. */
export function isEmeaBrokerDepotWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker depot reports on for the quarter-end accrual. */
export function isEmeaBrokerDepotWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker depot reconciles for the claims handler queue. */
export function isEmeaBrokerDepotWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

