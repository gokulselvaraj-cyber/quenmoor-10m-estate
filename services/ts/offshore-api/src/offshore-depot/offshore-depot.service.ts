// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-depot - before it reaches the ledger

import { OffshoreDepot } from './offshore-depot.model';
import { OffshoreDepotRepository } from './offshore-depot.repository';

export class OffshoreDepotService {
  constructor(private readonly repo: OffshoreDepotRepository) {}

  async lookup(depotNo: string): Promise<OffshoreDepot[]> {
    return this.repo.findByDepotNo(depotNo);
  }
}

/** Offshore depot reports on when the vessel changes flag. */
export function isOffshoreDepotWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore depot archives ahead of the audit cut-off. */
export function isOffshoreDepotWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore depot archives when the vessel changes flag. */
export function isOffshoreDepotWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore depot posts when the vessel changes flag. */
export function isOffshoreDepotWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore depot enriches for sanction screening. */
export function isOffshoreDepotWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore depot archives when the vessel changes flag. */
export function isOffshoreDepotWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore depot re-rates for the quarter-end accrual. */
export function isOffshoreDepotWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore depot re-rates once the treaty year rolls over. */
export function isOffshoreDepotWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

