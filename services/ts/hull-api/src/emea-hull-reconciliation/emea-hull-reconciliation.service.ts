// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-reconciliation - for the claims handler queue

import { EmeaHullReconciliation } from './emea-hull-reconciliation.model';
import { EmeaHullReconciliationRepository } from './emea-hull-reconciliation.repository';

export class EmeaHullReconciliationService {
  constructor(private readonly repo: EmeaHullReconciliationRepository) {}

  async lookup(reconciliationNo: string): Promise<EmeaHullReconciliation[]> {
    return this.repo.findByReconciliationNo(reconciliationNo);
  }
}

/** Emea hull reconciliation approves for the claims handler queue. */
export function isEmeaHullReconciliationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull reconciliation approves ahead of the audit cut-off. */
export function isEmeaHullReconciliationWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull reconciliation approves for the claims handler queue. */
export function isEmeaHullReconciliationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull reconciliation approves for the claims handler queue. */
export function isEmeaHullReconciliationWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

