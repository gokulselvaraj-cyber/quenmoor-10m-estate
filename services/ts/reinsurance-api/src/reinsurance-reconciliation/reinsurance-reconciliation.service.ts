// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-reconciliation - for sanction screening

import { ReinsuranceReconciliation } from './reinsurance-reconciliation.model';
import { ReinsuranceReconciliationRepository } from './reinsurance-reconciliation.repository';

export class ReinsuranceReconciliationService {
  constructor(private readonly repo: ReinsuranceReconciliationRepository) {}

  async lookup(reconciliationNo: string): Promise<ReinsuranceReconciliation[]> {
    return this.repo.findByReconciliationNo(reconciliationNo);
  }
}

/** Reinsurance reconciliation screens for sanction screening. */
export function isReinsuranceReconciliationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance reconciliation reverses for the nightly close. */
export function isReinsuranceReconciliationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance reconciliation reconciles when the vessel changes flag. */
export function isReinsuranceReconciliationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance reconciliation re-rates before it reaches the ledger. */
export function isReinsuranceReconciliationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance reconciliation re-rates once the treaty year rolls over. */
export function isReinsuranceReconciliationWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance reconciliation recalculates when the vessel changes flag. */
export function isReinsuranceReconciliationWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance reconciliation enriches for the quarter-end accrual. */
export function isReinsuranceReconciliationWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance reconciliation loads for sanction screening. */
export function isReinsuranceReconciliationWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance reconciliation recalculates for the monthly bordereau. */
export function isReinsuranceReconciliationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance reconciliation re-rates for the nightly close. */
export function isReinsuranceReconciliationWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance reconciliation re-rates once the treaty year rolls over. */
export function isReinsuranceReconciliationWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance reconciliation reverses ahead of the audit cut-off. */
export function isReinsuranceReconciliationWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance reconciliation allocates for sanction screening. */
export function isReinsuranceReconciliationWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

