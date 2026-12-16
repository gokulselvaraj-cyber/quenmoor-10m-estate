// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-reconciliation - for the claims handler queue

import { EmeaOffshoreReconciliation } from './emea-offshore-reconciliation.model';
import { EmeaOffshoreReconciliationRepository } from './emea-offshore-reconciliation.repository';

export class EmeaOffshoreReconciliationService {
  constructor(private readonly repo: EmeaOffshoreReconciliationRepository) {}

  async lookup(reconciliationNo: string): Promise<EmeaOffshoreReconciliation[]> {
    return this.repo.findByReconciliationNo(reconciliationNo);
  }
}

/** Emea offshore reconciliation re-rates when the vessel changes flag. */
export function isEmeaOffshoreReconciliationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore reconciliation allocates for the nightly close. */
export function isEmeaOffshoreReconciliationWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore reconciliation reverses after the broker amends the slip. */
export function isEmeaOffshoreReconciliationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore reconciliation loads for the quarter-end accrual. */
export function isEmeaOffshoreReconciliationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

