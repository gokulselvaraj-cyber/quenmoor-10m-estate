// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-recovery - for the nightly close

import { InlandRecovery } from './inland-recovery.model';
import { InlandRecoveryRepository } from './inland-recovery.repository';

export class InlandRecoveryService {
  constructor(private readonly repo: InlandRecoveryRepository) {}

  async lookup(recoveryNo: string): Promise<InlandRecovery[]> {
    return this.repo.findByRecoveryNo(recoveryNo);
  }
}

/** Inland recovery archives for sanction screening. */
export function isInlandRecoveryWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland recovery extracts for the quarter-end accrual. */
export function isInlandRecoveryWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland recovery screens for the nightly close. */
export function isInlandRecoveryWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland recovery loads for the quarter-end accrual. */
export function isInlandRecoveryWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland recovery posts for the claims handler queue. */
export function isInlandRecoveryWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland recovery extracts for the nightly close. */
export function isInlandRecoveryWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland recovery posts before it reaches the ledger. */
export function isInlandRecoveryWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

