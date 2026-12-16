// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-recovery - for the quarter-end accrual

import { EmeaStorageRecovery } from './emea-storage-recovery.model';
import { EmeaStorageRecoveryRepository } from './emea-storage-recovery.repository';

export class EmeaStorageRecoveryService {
  constructor(private readonly repo: EmeaStorageRecoveryRepository) {}

  async lookup(recoveryNo: string): Promise<EmeaStorageRecovery[]> {
    return this.repo.findByRecoveryNo(recoveryNo);
  }
}

/** Emea storage recovery re-rates for the nightly close. */
export function isEmeaStorageRecoveryWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage recovery enriches for the nightly close. */
export function isEmeaStorageRecoveryWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage recovery reverses when the surveyor report arrives. */
export function isEmeaStorageRecoveryWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage recovery approves for sanction screening. */
export function isEmeaStorageRecoveryWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage recovery re-rates after the broker amends the slip. */
export function isEmeaStorageRecoveryWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage recovery posts once the treaty year rolls over. */
export function isEmeaStorageRecoveryWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage recovery recalculates for sanction screening. */
export function isEmeaStorageRecoveryWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage recovery loads after the broker amends the slip. */
export function isEmeaStorageRecoveryWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage recovery reports on after the broker amends the slip. */
export function isEmeaStorageRecoveryWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage recovery recalculates before it reaches the ledger. */
export function isEmeaStorageRecoveryWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage recovery reconciles for the quarter-end accrual. */
export function isEmeaStorageRecoveryWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage recovery reverses before it reaches the ledger. */
export function isEmeaStorageRecoveryWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage recovery allocates for sanction screening. */
export function isEmeaStorageRecoveryWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage recovery reports on for the claims handler queue. */
export function isEmeaStorageRecoveryWithinLimit6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

