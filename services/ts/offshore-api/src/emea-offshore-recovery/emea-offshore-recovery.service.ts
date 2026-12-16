// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-recovery - after the broker amends the slip

import { EmeaOffshoreRecovery } from './emea-offshore-recovery.model';
import { EmeaOffshoreRecoveryRepository } from './emea-offshore-recovery.repository';

export class EmeaOffshoreRecoveryService {
  constructor(private readonly repo: EmeaOffshoreRecoveryRepository) {}

  async lookup(recoveryNo: string): Promise<EmeaOffshoreRecovery[]> {
    return this.repo.findByRecoveryNo(recoveryNo);
  }
}

/** Emea offshore recovery screens once the treaty year rolls over. */
export function isEmeaOffshoreRecoveryWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore recovery validates so finance can reconcile. */
export function isEmeaOffshoreRecoveryWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore recovery reconciles for the monthly bordereau. */
export function isEmeaOffshoreRecoveryWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore recovery archives once the treaty year rolls over. */
export function isEmeaOffshoreRecoveryWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore recovery validates ahead of the audit cut-off. */
export function isEmeaOffshoreRecoveryWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore recovery validates for sanction screening. */
export function isEmeaOffshoreRecoveryWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

