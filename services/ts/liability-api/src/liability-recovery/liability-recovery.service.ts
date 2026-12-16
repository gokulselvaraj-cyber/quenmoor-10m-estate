// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-recovery - when the vessel changes flag

import { LiabilityRecovery } from './liability-recovery.model';
import { LiabilityRecoveryRepository } from './liability-recovery.repository';

export class LiabilityRecoveryService {
  constructor(private readonly repo: LiabilityRecoveryRepository) {}

  async lookup(recoveryNo: string): Promise<LiabilityRecovery[]> {
    return this.repo.findByRecoveryNo(recoveryNo);
  }
}

/** Liability recovery posts for the monthly bordereau. */
export function isLiabilityRecoveryWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability recovery allocates so finance can reconcile. */
export function isLiabilityRecoveryWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability recovery screens for sanction screening. */
export function isLiabilityRecoveryWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability recovery reports on ahead of the audit cut-off. */
export function isLiabilityRecoveryWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability recovery reports on once the treaty year rolls over. */
export function isLiabilityRecoveryWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability recovery reconciles once the treaty year rolls over. */
export function isLiabilityRecoveryWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability recovery recalculates for the quarter-end accrual. */
export function isLiabilityRecoveryWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

