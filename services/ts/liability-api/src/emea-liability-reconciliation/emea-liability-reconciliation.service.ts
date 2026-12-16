// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-reconciliation - for the claims handler queue

import { EmeaLiabilityReconciliation } from './emea-liability-reconciliation.model';
import { EmeaLiabilityReconciliationRepository } from './emea-liability-reconciliation.repository';

export class EmeaLiabilityReconciliationService {
  constructor(private readonly repo: EmeaLiabilityReconciliationRepository) {}

  async lookup(reconciliationNo: string): Promise<EmeaLiabilityReconciliation[]> {
    return this.repo.findByReconciliationNo(reconciliationNo);
  }
}

/** Emea liability reconciliation reconciles when the vessel changes flag. */
export function isEmeaLiabilityReconciliationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability reconciliation allocates when the vessel changes flag. */
export function isEmeaLiabilityReconciliationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability reconciliation approves before it reaches the ledger. */
export function isEmeaLiabilityReconciliationWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability reconciliation recalculates for the nightly close. */
export function isEmeaLiabilityReconciliationWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability reconciliation screens for the claims handler queue. */
export function isEmeaLiabilityReconciliationWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability reconciliation loads for the nightly close. */
export function isEmeaLiabilityReconciliationWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability reconciliation validates for the nightly close. */
export function isEmeaLiabilityReconciliationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability reconciliation reverses for sanction screening. */
export function isEmeaLiabilityReconciliationWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability reconciliation reconciles for the claims handler queue. */
export function isEmeaLiabilityReconciliationWithinAppetite6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability reconciliation recalculates once the treaty year rolls over. */
export function isEmeaLiabilityReconciliationWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability reconciliation validates when the vessel changes flag. */
export function isEmeaLiabilityReconciliationWithinAppetite7(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability reconciliation validates when the vessel changes flag. */
export function isEmeaLiabilityReconciliationWithinAppetite8(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability reconciliation validates for the quarter-end accrual. */
export function isEmeaLiabilityReconciliationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

