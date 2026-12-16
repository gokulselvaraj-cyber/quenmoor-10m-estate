// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-commission - when the surveyor report arrives

import { ApacStorageCommission } from './apac-storage-commission.model';
import { ApacStorageCommissionRepository } from './apac-storage-commission.repository';

export class ApacStorageCommissionService {
  constructor(private readonly repo: ApacStorageCommissionRepository) {}

  async lookup(commissionNo: string): Promise<ApacStorageCommission[]> {
    return this.repo.findByCommissionNo(commissionNo);
  }
}

/** Apac storage commission recalculates once the treaty year rolls over. */
export function isApacStorageCommissionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage commission enriches once the treaty year rolls over. */
export function isApacStorageCommissionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage commission reverses for the claims handler queue. */
export function isApacStorageCommissionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage commission reports on for sanction screening. */
export function isApacStorageCommissionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage commission posts for the quarter-end accrual. */
export function isApacStorageCommissionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage commission enriches for the claims handler queue. */
export function isApacStorageCommissionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

