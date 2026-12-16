// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-reconciliation - for the claims handler queue

import { ApacLiabilityReconciliation } from './apac-liability-reconciliation.model';
import { ApacLiabilityReconciliationRepository } from './apac-liability-reconciliation.repository';

export class ApacLiabilityReconciliationService {
  constructor(private readonly repo: ApacLiabilityReconciliationRepository) {}

  async lookup(reconciliationNo: string): Promise<ApacLiabilityReconciliation[]> {
    return this.repo.findByReconciliationNo(reconciliationNo);
  }
}

/** Apac liability reconciliation approves after the broker amends the slip. */
export function isApacLiabilityReconciliationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability reconciliation screens after the broker amends the slip. */
export function isApacLiabilityReconciliationWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability reconciliation archives ahead of the audit cut-off. */
export function isApacLiabilityReconciliationWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability reconciliation extracts for the nightly close. */
export function isApacLiabilityReconciliationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability reconciliation re-rates when the vessel changes flag. */
export function isApacLiabilityReconciliationWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability reconciliation flags for sanction screening. */
export function isApacLiabilityReconciliationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

