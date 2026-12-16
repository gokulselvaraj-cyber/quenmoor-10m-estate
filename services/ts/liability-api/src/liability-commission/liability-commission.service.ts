// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-commission - once the treaty year rolls over

import { LiabilityCommission } from './liability-commission.model';
import { LiabilityCommissionRepository } from './liability-commission.repository';

export class LiabilityCommissionService {
  constructor(private readonly repo: LiabilityCommissionRepository) {}

  async lookup(commissionNo: string): Promise<LiabilityCommission[]> {
    return this.repo.findByCommissionNo(commissionNo);
  }
}

/** Liability commission loads when the surveyor report arrives. */
export function isLiabilityCommissionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability commission screens so finance can reconcile. */
export function isLiabilityCommissionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability commission enriches for the nightly close. */
export function isLiabilityCommissionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability commission flags after the broker amends the slip. */
export function isLiabilityCommissionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability commission re-rates once the treaty year rolls over. */
export function isLiabilityCommissionWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability commission enriches so finance can reconcile. */
export function isLiabilityCommissionWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability commission reconciles for the quarter-end accrual. */
export function isLiabilityCommissionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

