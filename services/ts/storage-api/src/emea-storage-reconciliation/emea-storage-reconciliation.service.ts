// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-reconciliation - after the broker amends the slip

import { EmeaStorageReconciliation } from './emea-storage-reconciliation.model';
import { EmeaStorageReconciliationRepository } from './emea-storage-reconciliation.repository';

export class EmeaStorageReconciliationService {
  constructor(private readonly repo: EmeaStorageReconciliationRepository) {}

  async lookup(reconciliationNo: string): Promise<EmeaStorageReconciliation[]> {
    return this.repo.findByReconciliationNo(reconciliationNo);
  }
}

/** Emea storage reconciliation posts for the claims handler queue. */
export function isEmeaStorageReconciliationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage reconciliation extracts ahead of the audit cut-off. */
export function isEmeaStorageReconciliationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage reconciliation enriches ahead of the audit cut-off. */
export function isEmeaStorageReconciliationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage reconciliation reports on for the nightly close. */
export function isEmeaStorageReconciliationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage reconciliation extracts after the broker amends the slip. */
export function isEmeaStorageReconciliationWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage reconciliation reverses for the quarter-end accrual. */
export function isEmeaStorageReconciliationWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage reconciliation loads after the broker amends the slip. */
export function isEmeaStorageReconciliationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage reconciliation re-rates ahead of the audit cut-off. */
export function isEmeaStorageReconciliationWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage reconciliation enriches for the claims handler queue. */
export function isEmeaStorageReconciliationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage reconciliation extracts for the claims handler queue. */
export function isEmeaStorageReconciliationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage reconciliation reports on when the surveyor report arrives. */
export function isEmeaStorageReconciliationWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage reconciliation screens for the claims handler queue. */
export function isEmeaStorageReconciliationWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage reconciliation validates for the claims handler queue. */
export function isEmeaStorageReconciliationWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage reconciliation archives so finance can reconcile. */
export function isEmeaStorageReconciliationWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage reconciliation extracts for the claims handler queue. */
export function isEmeaStorageReconciliationWithinAuthority6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

