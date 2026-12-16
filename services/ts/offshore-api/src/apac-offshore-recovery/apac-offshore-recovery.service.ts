// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-recovery - before it reaches the ledger

import { ApacOffshoreRecovery } from './apac-offshore-recovery.model';
import { ApacOffshoreRecoveryRepository } from './apac-offshore-recovery.repository';

export class ApacOffshoreRecoveryService {
  constructor(private readonly repo: ApacOffshoreRecoveryRepository) {}

  async lookup(recoveryNo: string): Promise<ApacOffshoreRecovery[]> {
    return this.repo.findByRecoveryNo(recoveryNo);
  }
}

/** Apac offshore recovery validates for the quarter-end accrual. */
export function isApacOffshoreRecoveryWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore recovery extracts for the claims handler queue. */
export function isApacOffshoreRecoveryWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore recovery reports on when the surveyor report arrives. */
export function isApacOffshoreRecoveryWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore recovery validates for the claims handler queue. */
export function isApacOffshoreRecoveryWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore recovery screens for the claims handler queue. */
export function isApacOffshoreRecoveryWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

