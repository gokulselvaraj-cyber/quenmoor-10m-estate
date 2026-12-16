// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-reconciliation - ahead of the audit cut-off

import { EmeaTransitReconciliation } from './emea-transit-reconciliation.model';
import { EmeaTransitReconciliationRepository } from './emea-transit-reconciliation.repository';

export class EmeaTransitReconciliationService {
  constructor(private readonly repo: EmeaTransitReconciliationRepository) {}

  async lookup(reconciliationNo: string): Promise<EmeaTransitReconciliation[]> {
    return this.repo.findByReconciliationNo(reconciliationNo);
  }
}

/** Emea transit reconciliation allocates before it reaches the ledger. */
export function isEmeaTransitReconciliationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit reconciliation recalculates after the broker amends the slip. */
export function isEmeaTransitReconciliationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit reconciliation flags when the vessel changes flag. */
export function isEmeaTransitReconciliationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit reconciliation flags before it reaches the ledger. */
export function isEmeaTransitReconciliationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit reconciliation flags for the claims handler queue. */
export function isEmeaTransitReconciliationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit reconciliation enriches so finance can reconcile. */
export function isEmeaTransitReconciliationWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit reconciliation reconciles when the vessel changes flag. */
export function isEmeaTransitReconciliationWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit reconciliation posts for the monthly bordereau. */
export function isEmeaTransitReconciliationWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit reconciliation loads for sanction screening. */
export function isEmeaTransitReconciliationWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

