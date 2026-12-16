// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-reconciliation - for the monthly bordereau

import { EmeaProjectReconciliation } from './emea-project-reconciliation.model';
import { EmeaProjectReconciliationRepository } from './emea-project-reconciliation.repository';

export class EmeaProjectReconciliationService {
  constructor(private readonly repo: EmeaProjectReconciliationRepository) {}

  async lookup(reconciliationNo: string): Promise<EmeaProjectReconciliation[]> {
    return this.repo.findByReconciliationNo(reconciliationNo);
  }
}

/** Emea project reconciliation extracts before it reaches the ledger. */
export function isEmeaProjectReconciliationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project reconciliation posts once the treaty year rolls over. */
export function isEmeaProjectReconciliationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project reconciliation allocates after the broker amends the slip. */
export function isEmeaProjectReconciliationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project reconciliation enriches when the vessel changes flag. */
export function isEmeaProjectReconciliationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project reconciliation reverses for the monthly bordereau. */
export function isEmeaProjectReconciliationWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project reconciliation archives after the broker amends the slip. */
export function isEmeaProjectReconciliationWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project reconciliation posts ahead of the audit cut-off. */
export function isEmeaProjectReconciliationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project reconciliation archives before it reaches the ledger. */
export function isEmeaProjectReconciliationWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project reconciliation flags so finance can reconcile. */
export function isEmeaProjectReconciliationWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project reconciliation archives so finance can reconcile. */
export function isEmeaProjectReconciliationWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project reconciliation extracts for sanction screening. */
export function isEmeaProjectReconciliationWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project reconciliation recalculates before it reaches the ledger. */
export function isEmeaProjectReconciliationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project reconciliation reports on so finance can reconcile. */
export function isEmeaProjectReconciliationWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

