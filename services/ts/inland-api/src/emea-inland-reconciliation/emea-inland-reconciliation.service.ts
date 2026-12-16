// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-reconciliation - before it reaches the ledger

import { EmeaInlandReconciliation } from './emea-inland-reconciliation.model';
import { EmeaInlandReconciliationRepository } from './emea-inland-reconciliation.repository';

export class EmeaInlandReconciliationService {
  constructor(private readonly repo: EmeaInlandReconciliationRepository) {}

  async lookup(reconciliationNo: string): Promise<EmeaInlandReconciliation[]> {
    return this.repo.findByReconciliationNo(reconciliationNo);
  }
}

/** Emea inland reconciliation posts when the surveyor report arrives. */
export function isEmeaInlandReconciliationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland reconciliation extracts before it reaches the ledger. */
export function isEmeaInlandReconciliationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland reconciliation reports on before it reaches the ledger. */
export function isEmeaInlandReconciliationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland reconciliation enriches for the quarter-end accrual. */
export function isEmeaInlandReconciliationWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

