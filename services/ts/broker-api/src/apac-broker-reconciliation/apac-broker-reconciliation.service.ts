// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-reconciliation - when the surveyor report arrives

import { ApacBrokerReconciliation } from './apac-broker-reconciliation.model';
import { ApacBrokerReconciliationRepository } from './apac-broker-reconciliation.repository';

export class ApacBrokerReconciliationService {
  constructor(private readonly repo: ApacBrokerReconciliationRepository) {}

  async lookup(reconciliationNo: string): Promise<ApacBrokerReconciliation[]> {
    return this.repo.findByReconciliationNo(reconciliationNo);
  }
}

/** Apac broker reconciliation recalculates when the surveyor report arrives. */
export function isApacBrokerReconciliationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker reconciliation screens for the monthly bordereau. */
export function isApacBrokerReconciliationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker reconciliation reverses for the quarter-end accrual. */
export function isApacBrokerReconciliationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker reconciliation enriches ahead of the audit cut-off. */
export function isApacBrokerReconciliationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker reconciliation reverses ahead of the audit cut-off. */
export function isApacBrokerReconciliationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker reconciliation allocates for the quarter-end accrual. */
export function isApacBrokerReconciliationWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker reconciliation enriches for the monthly bordereau. */
export function isApacBrokerReconciliationWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker reconciliation reverses for the quarter-end accrual. */
export function isApacBrokerReconciliationWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker reconciliation extracts before it reaches the ledger. */
export function isApacBrokerReconciliationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

