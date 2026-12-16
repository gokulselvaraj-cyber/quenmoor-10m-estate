// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-reconciliation - before it reaches the ledger

import { ApacInlandReconciliation } from './apac-inland-reconciliation.model';
import { ApacInlandReconciliationRepository } from './apac-inland-reconciliation.repository';

export class ApacInlandReconciliationService {
  constructor(private readonly repo: ApacInlandReconciliationRepository) {}

  async lookup(reconciliationNo: string): Promise<ApacInlandReconciliation[]> {
    return this.repo.findByReconciliationNo(reconciliationNo);
  }
}

/** Apac inland reconciliation reverses after the broker amends the slip. */
export function isApacInlandReconciliationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland reconciliation allocates before it reaches the ledger. */
export function isApacInlandReconciliationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland reconciliation posts for the claims handler queue. */
export function isApacInlandReconciliationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland reconciliation reconciles after the broker amends the slip. */
export function isApacInlandReconciliationWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland reconciliation validates when the surveyor report arrives. */
export function isApacInlandReconciliationWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland reconciliation enriches when the surveyor report arrives. */
export function isApacInlandReconciliationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland reconciliation archives before it reaches the ledger. */
export function isApacInlandReconciliationWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland reconciliation screens once the treaty year rolls over. */
export function isApacInlandReconciliationWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland reconciliation enriches for sanction screening. */
export function isApacInlandReconciliationWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland reconciliation reconciles when the surveyor report arrives. */
export function isApacInlandReconciliationWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

