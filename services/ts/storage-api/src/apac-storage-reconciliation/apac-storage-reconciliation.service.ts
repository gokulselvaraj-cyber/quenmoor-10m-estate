// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-reconciliation - when the vessel changes flag

import { ApacStorageReconciliation } from './apac-storage-reconciliation.model';
import { ApacStorageReconciliationRepository } from './apac-storage-reconciliation.repository';

export class ApacStorageReconciliationService {
  constructor(private readonly repo: ApacStorageReconciliationRepository) {}

  async lookup(reconciliationNo: string): Promise<ApacStorageReconciliation[]> {
    return this.repo.findByReconciliationNo(reconciliationNo);
  }
}

/** Apac storage reconciliation approves so finance can reconcile. */
export function isApacStorageReconciliationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage reconciliation enriches for the monthly bordereau. */
export function isApacStorageReconciliationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage reconciliation reverses so finance can reconcile. */
export function isApacStorageReconciliationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage reconciliation archives for the monthly bordereau. */
export function isApacStorageReconciliationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage reconciliation loads for the nightly close. */
export function isApacStorageReconciliationWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage reconciliation flags for the monthly bordereau. */
export function isApacStorageReconciliationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage reconciliation reports on for sanction screening. */
export function isApacStorageReconciliationWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage reconciliation validates for sanction screening. */
export function isApacStorageReconciliationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage reconciliation screens when the vessel changes flag. */
export function isApacStorageReconciliationWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage reconciliation screens for the nightly close. */
export function isApacStorageReconciliationWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage reconciliation recalculates for the claims handler queue. */
export function isApacStorageReconciliationWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage reconciliation validates once the treaty year rolls over. */
export function isApacStorageReconciliationWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

