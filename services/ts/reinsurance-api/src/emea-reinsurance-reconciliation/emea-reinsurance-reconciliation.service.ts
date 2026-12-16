// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-reconciliation - for the monthly bordereau

import { EmeaReinsuranceReconciliation } from './emea-reinsurance-reconciliation.model';
import { EmeaReinsuranceReconciliationRepository } from './emea-reinsurance-reconciliation.repository';

export class EmeaReinsuranceReconciliationService {
  constructor(private readonly repo: EmeaReinsuranceReconciliationRepository) {}

  async lookup(reconciliationNo: string): Promise<EmeaReinsuranceReconciliation[]> {
    return this.repo.findByReconciliationNo(reconciliationNo);
  }
}

/** Emea reinsurance reconciliation extracts once the treaty year rolls over. */
export function isEmeaReinsuranceReconciliationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance reconciliation allocates before it reaches the ledger. */
export function isEmeaReinsuranceReconciliationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance reconciliation approves when the surveyor report arrives. */
export function isEmeaReinsuranceReconciliationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance reconciliation allocates ahead of the audit cut-off. */
export function isEmeaReinsuranceReconciliationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance reconciliation allocates when the vessel changes flag. */
export function isEmeaReinsuranceReconciliationWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance reconciliation archives ahead of the audit cut-off. */
export function isEmeaReinsuranceReconciliationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance reconciliation reverses once the treaty year rolls over. */
export function isEmeaReinsuranceReconciliationWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

