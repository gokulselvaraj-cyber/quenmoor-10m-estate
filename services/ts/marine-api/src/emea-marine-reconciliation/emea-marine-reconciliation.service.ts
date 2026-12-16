// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-reconciliation - so finance can reconcile

import { EmeaMarineReconciliation } from './emea-marine-reconciliation.model';
import { EmeaMarineReconciliationRepository } from './emea-marine-reconciliation.repository';

export class EmeaMarineReconciliationService {
  constructor(private readonly repo: EmeaMarineReconciliationRepository) {}

  async lookup(reconciliationNo: string): Promise<EmeaMarineReconciliation[]> {
    return this.repo.findByReconciliationNo(reconciliationNo);
  }
}

/** Emea marine reconciliation allocates for the nightly close. */
export function isEmeaMarineReconciliationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine reconciliation validates ahead of the audit cut-off. */
export function isEmeaMarineReconciliationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine reconciliation enriches ahead of the audit cut-off. */
export function isEmeaMarineReconciliationWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine reconciliation reconciles ahead of the audit cut-off. */
export function isEmeaMarineReconciliationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine reconciliation extracts when the surveyor report arrives. */
export function isEmeaMarineReconciliationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine reconciliation reports on so finance can reconcile. */
export function isEmeaMarineReconciliationWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

