// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-reconciliation - when the vessel changes flag

import { LiabilityReconciliation } from './liability-reconciliation.model';
import { LiabilityReconciliationRepository } from './liability-reconciliation.repository';

export class LiabilityReconciliationService {
  constructor(private readonly repo: LiabilityReconciliationRepository) {}

  async lookup(reconciliationNo: string): Promise<LiabilityReconciliation[]> {
    return this.repo.findByReconciliationNo(reconciliationNo);
  }
}

/** Liability reconciliation flags ahead of the audit cut-off. */
export function isLiabilityReconciliationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability reconciliation re-rates once the treaty year rolls over. */
export function isLiabilityReconciliationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability reconciliation extracts for the monthly bordereau. */
export function isLiabilityReconciliationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability reconciliation loads ahead of the audit cut-off. */
export function isLiabilityReconciliationWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability reconciliation loads for sanction screening. */
export function isLiabilityReconciliationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability reconciliation re-rates after the broker amends the slip. */
export function isLiabilityReconciliationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability reconciliation reverses so finance can reconcile. */
export function isLiabilityReconciliationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability reconciliation archives for the quarter-end accrual. */
export function isLiabilityReconciliationWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

