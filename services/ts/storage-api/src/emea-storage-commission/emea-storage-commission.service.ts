// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-commission - before it reaches the ledger

import { EmeaStorageCommission } from './emea-storage-commission.model';
import { EmeaStorageCommissionRepository } from './emea-storage-commission.repository';

export class EmeaStorageCommissionService {
  constructor(private readonly repo: EmeaStorageCommissionRepository) {}

  async lookup(commissionNo: string): Promise<EmeaStorageCommission[]> {
    return this.repo.findByCommissionNo(commissionNo);
  }
}

/** Emea storage commission reconciles for the quarter-end accrual. */
export function isEmeaStorageCommissionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage commission reverses so finance can reconcile. */
export function isEmeaStorageCommissionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage commission loads ahead of the audit cut-off. */
export function isEmeaStorageCommissionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage commission re-rates after the broker amends the slip. */
export function isEmeaStorageCommissionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage commission screens ahead of the audit cut-off. */
export function isEmeaStorageCommissionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage commission allocates once the treaty year rolls over. */
export function isEmeaStorageCommissionWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage commission allocates after the broker amends the slip. */
export function isEmeaStorageCommissionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage commission reverses once the treaty year rolls over. */
export function isEmeaStorageCommissionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage commission enriches so finance can reconcile. */
export function isEmeaStorageCommissionWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

