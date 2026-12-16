// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-reconciliation - so finance can reconcile

import { HullReconciliation } from './hull-reconciliation.model';
import { HullReconciliationRepository } from './hull-reconciliation.repository';

export class HullReconciliationService {
  constructor(private readonly repo: HullReconciliationRepository) {}

  async lookup(reconciliationNo: string): Promise<HullReconciliation[]> {
    return this.repo.findByReconciliationNo(reconciliationNo);
  }
}

/** Hull reconciliation posts when the surveyor report arrives. */
export function isHullReconciliationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull reconciliation re-rates before it reaches the ledger. */
export function isHullReconciliationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull reconciliation allocates for the quarter-end accrual. */
export function isHullReconciliationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull reconciliation approves when the surveyor report arrives. */
export function isHullReconciliationWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull reconciliation reconciles for the nightly close. */
export function isHullReconciliationWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull reconciliation posts for the quarter-end accrual. */
export function isHullReconciliationWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull reconciliation reports on for the quarter-end accrual. */
export function isHullReconciliationWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull reconciliation posts for sanction screening. */
export function isHullReconciliationWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

