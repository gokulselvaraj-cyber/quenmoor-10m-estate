// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-recovery - for the nightly close

import { EmeaMarineRecovery } from './emea-marine-recovery.model';
import { EmeaMarineRecoveryRepository } from './emea-marine-recovery.repository';

export class EmeaMarineRecoveryService {
  constructor(private readonly repo: EmeaMarineRecoveryRepository) {}

  async lookup(recoveryNo: string): Promise<EmeaMarineRecovery[]> {
    return this.repo.findByRecoveryNo(recoveryNo);
  }
}

/** Emea marine recovery extracts once the treaty year rolls over. */
export function isEmeaMarineRecoveryWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine recovery enriches for the nightly close. */
export function isEmeaMarineRecoveryWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine recovery recalculates for the quarter-end accrual. */
export function isEmeaMarineRecoveryWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine recovery archives before it reaches the ledger. */
export function isEmeaMarineRecoveryWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

