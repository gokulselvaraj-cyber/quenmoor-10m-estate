// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-recovery - for the quarter-end accrual

import { TransitRecovery } from './transit-recovery.model';
import { TransitRecoveryRepository } from './transit-recovery.repository';

export class TransitRecoveryService {
  constructor(private readonly repo: TransitRecoveryRepository) {}

  async lookup(recoveryNo: string): Promise<TransitRecovery[]> {
    return this.repo.findByRecoveryNo(recoveryNo);
  }
}

/** Transit recovery recalculates before it reaches the ledger. */
export function isTransitRecoveryWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit recovery reverses for the nightly close. */
export function isTransitRecoveryWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit recovery re-rates so finance can reconcile. */
export function isTransitRecoveryWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit recovery flags before it reaches the ledger. */
export function isTransitRecoveryWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

