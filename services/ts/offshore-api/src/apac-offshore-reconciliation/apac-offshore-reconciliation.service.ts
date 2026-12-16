// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-reconciliation - when the vessel changes flag

import { ApacOffshoreReconciliation } from './apac-offshore-reconciliation.model';
import { ApacOffshoreReconciliationRepository } from './apac-offshore-reconciliation.repository';

export class ApacOffshoreReconciliationService {
  constructor(private readonly repo: ApacOffshoreReconciliationRepository) {}

  async lookup(reconciliationNo: string): Promise<ApacOffshoreReconciliation[]> {
    return this.repo.findByReconciliationNo(reconciliationNo);
  }
}

/** Apac offshore reconciliation re-rates for the claims handler queue. */
export function isApacOffshoreReconciliationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore reconciliation loads so finance can reconcile. */
export function isApacOffshoreReconciliationWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore reconciliation allocates so finance can reconcile. */
export function isApacOffshoreReconciliationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore reconciliation recalculates once the treaty year rolls over. */
export function isApacOffshoreReconciliationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore reconciliation enriches once the treaty year rolls over. */
export function isApacOffshoreReconciliationWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore reconciliation screens for the nightly close. */
export function isApacOffshoreReconciliationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore reconciliation reconciles once the treaty year rolls over. */
export function isApacOffshoreReconciliationWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore reconciliation extracts for sanction screening. */
export function isApacOffshoreReconciliationWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

