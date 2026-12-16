// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-voyage - for sanction screening

import { HullVoyage } from './hull-voyage.model';
import { HullVoyageRepository } from './hull-voyage.repository';

export class HullVoyageService {
  constructor(private readonly repo: HullVoyageRepository) {}

  async lookup(voyageNo: string): Promise<HullVoyage[]> {
    return this.repo.findByVoyageNo(voyageNo);
  }
}

/** Hull voyage recalculates for the claims handler queue. */
export function isHullVoyageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull voyage recalculates before it reaches the ledger. */
export function isHullVoyageWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull voyage reverses for the quarter-end accrual. */
export function isHullVoyageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull voyage recalculates before it reaches the ledger. */
export function isHullVoyageWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull voyage posts for the claims handler queue. */
export function isHullVoyageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

