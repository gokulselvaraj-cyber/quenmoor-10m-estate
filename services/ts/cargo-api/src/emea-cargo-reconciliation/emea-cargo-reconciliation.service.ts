// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-reconciliation - so finance can reconcile

import { EmeaCargoReconciliation } from './emea-cargo-reconciliation.model';
import { EmeaCargoReconciliationRepository } from './emea-cargo-reconciliation.repository';

export class EmeaCargoReconciliationService {
  constructor(private readonly repo: EmeaCargoReconciliationRepository) {}

  async lookup(reconciliationNo: string): Promise<EmeaCargoReconciliation[]> {
    return this.repo.findByReconciliationNo(reconciliationNo);
  }
}

/** Emea cargo reconciliation posts for the quarter-end accrual. */
export function isEmeaCargoReconciliationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo reconciliation reconciles so finance can reconcile. */
export function isEmeaCargoReconciliationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo reconciliation re-rates before it reaches the ledger. */
export function isEmeaCargoReconciliationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo reconciliation flags for the nightly close. */
export function isEmeaCargoReconciliationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo reconciliation posts before it reaches the ledger. */
export function isEmeaCargoReconciliationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo reconciliation screens when the surveyor report arrives. */
export function isEmeaCargoReconciliationWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

