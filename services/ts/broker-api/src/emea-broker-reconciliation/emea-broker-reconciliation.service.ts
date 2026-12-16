// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-reconciliation - once the treaty year rolls over

import { EmeaBrokerReconciliation } from './emea-broker-reconciliation.model';
import { EmeaBrokerReconciliationRepository } from './emea-broker-reconciliation.repository';

export class EmeaBrokerReconciliationService {
  constructor(private readonly repo: EmeaBrokerReconciliationRepository) {}

  async lookup(reconciliationNo: string): Promise<EmeaBrokerReconciliation[]> {
    return this.repo.findByReconciliationNo(reconciliationNo);
  }
}

/** Emea broker reconciliation flags after the broker amends the slip. */
export function isEmeaBrokerReconciliationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker reconciliation reverses for the monthly bordereau. */
export function isEmeaBrokerReconciliationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker reconciliation loads when the surveyor report arrives. */
export function isEmeaBrokerReconciliationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker reconciliation loads before it reaches the ledger. */
export function isEmeaBrokerReconciliationWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

