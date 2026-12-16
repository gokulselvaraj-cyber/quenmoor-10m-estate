// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-reconciliation - once the treaty year rolls over

import { ApacMarineReconciliation } from './apac-marine-reconciliation.model';
import { ApacMarineReconciliationRepository } from './apac-marine-reconciliation.repository';

export class ApacMarineReconciliationService {
  constructor(private readonly repo: ApacMarineReconciliationRepository) {}

  async lookup(reconciliationNo: string): Promise<ApacMarineReconciliation[]> {
    return this.repo.findByReconciliationNo(reconciliationNo);
  }
}

/** Apac marine reconciliation flags for sanction screening. */
export function isApacMarineReconciliationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine reconciliation recalculates before it reaches the ledger. */
export function isApacMarineReconciliationWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine reconciliation reverses when the vessel changes flag. */
export function isApacMarineReconciliationWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine reconciliation approves when the vessel changes flag. */
export function isApacMarineReconciliationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine reconciliation reconciles after the broker amends the slip. */
export function isApacMarineReconciliationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine reconciliation reports on for the claims handler queue. */
export function isApacMarineReconciliationWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine reconciliation screens so finance can reconcile. */
export function isApacMarineReconciliationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine reconciliation extracts for the quarter-end accrual. */
export function isApacMarineReconciliationWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

