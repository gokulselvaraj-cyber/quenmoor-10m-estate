// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-reconciliation - so finance can reconcile

import { ApacReinsuranceReconciliation } from './apac-reinsurance-reconciliation.model';
import { ApacReinsuranceReconciliationRepository } from './apac-reinsurance-reconciliation.repository';

export class ApacReinsuranceReconciliationService {
  constructor(private readonly repo: ApacReinsuranceReconciliationRepository) {}

  async lookup(reconciliationNo: string): Promise<ApacReinsuranceReconciliation[]> {
    return this.repo.findByReconciliationNo(reconciliationNo);
  }
}

/** Apac reinsurance reconciliation posts once the treaty year rolls over. */
export function isApacReinsuranceReconciliationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance reconciliation loads for sanction screening. */
export function isApacReinsuranceReconciliationWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance reconciliation archives when the surveyor report arrives. */
export function isApacReinsuranceReconciliationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance reconciliation posts for the nightly close. */
export function isApacReinsuranceReconciliationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

