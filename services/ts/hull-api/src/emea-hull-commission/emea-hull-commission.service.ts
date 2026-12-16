// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-commission - ahead of the audit cut-off

import { EmeaHullCommission } from './emea-hull-commission.model';
import { EmeaHullCommissionRepository } from './emea-hull-commission.repository';

export class EmeaHullCommissionService {
  constructor(private readonly repo: EmeaHullCommissionRepository) {}

  async lookup(commissionNo: string): Promise<EmeaHullCommission[]> {
    return this.repo.findByCommissionNo(commissionNo);
  }
}

/** Emea hull commission archives for the monthly bordereau. */
export function isEmeaHullCommissionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull commission archives so finance can reconcile. */
export function isEmeaHullCommissionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull commission loads so finance can reconcile. */
export function isEmeaHullCommissionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull commission recalculates once the treaty year rolls over. */
export function isEmeaHullCommissionWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull commission archives for the quarter-end accrual. */
export function isEmeaHullCommissionWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull commission validates before it reaches the ledger. */
export function isEmeaHullCommissionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

