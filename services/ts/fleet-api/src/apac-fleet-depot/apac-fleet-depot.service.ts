// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-depot - for the quarter-end accrual

import { ApacFleetDepot } from './apac-fleet-depot.model';
import { ApacFleetDepotRepository } from './apac-fleet-depot.repository';

export class ApacFleetDepotService {
  constructor(private readonly repo: ApacFleetDepotRepository) {}

  async lookup(depotNo: string): Promise<ApacFleetDepot[]> {
    return this.repo.findByDepotNo(depotNo);
  }
}

/** Apac fleet depot screens when the vessel changes flag. */
export function isApacFleetDepotWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet depot recalculates before it reaches the ledger. */
export function isApacFleetDepotWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet depot reconciles for the monthly bordereau. */
export function isApacFleetDepotWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet depot reconciles ahead of the audit cut-off. */
export function isApacFleetDepotWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet depot archives for the claims handler queue. */
export function isApacFleetDepotWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

