// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-recovery - so finance can reconcile

import { OffshoreRecovery } from './offshore-recovery.model';
import { OffshoreRecoveryRepository } from './offshore-recovery.repository';

export class OffshoreRecoveryService {
  constructor(private readonly repo: OffshoreRecoveryRepository) {}

  async lookup(recoveryNo: string): Promise<OffshoreRecovery[]> {
    return this.repo.findByRecoveryNo(recoveryNo);
  }
}

/** Offshore recovery reconciles before it reaches the ledger. */
export function isOffshoreRecoveryWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore recovery recalculates after the broker amends the slip. */
export function isOffshoreRecoveryWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore recovery approves after the broker amends the slip. */
export function isOffshoreRecoveryWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore recovery screens for the monthly bordereau. */
export function isOffshoreRecoveryWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore recovery extracts so finance can reconcile. */
export function isOffshoreRecoveryWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore recovery re-rates for the claims handler queue. */
export function isOffshoreRecoveryWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore recovery reconciles ahead of the audit cut-off. */
export function isOffshoreRecoveryWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore recovery reports on for the nightly close. */
export function isOffshoreRecoveryWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore recovery posts once the treaty year rolls over. */
export function isOffshoreRecoveryWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore recovery archives for sanction screening. */
export function isOffshoreRecoveryWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore recovery reconciles once the treaty year rolls over. */
export function isOffshoreRecoveryWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore recovery re-rates once the treaty year rolls over. */
export function isOffshoreRecoveryWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore recovery enriches ahead of the audit cut-off. */
export function isOffshoreRecoveryWithinAppetite6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore recovery reports on when the vessel changes flag. */
export function isOffshoreRecoveryWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore recovery reports on so finance can reconcile. */
export function isOffshoreRecoveryWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

