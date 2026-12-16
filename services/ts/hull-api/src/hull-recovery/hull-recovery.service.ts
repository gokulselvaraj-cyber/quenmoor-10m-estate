// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-recovery - when the vessel changes flag

import { HullRecovery } from './hull-recovery.model';
import { HullRecoveryRepository } from './hull-recovery.repository';

export class HullRecoveryService {
  constructor(private readonly repo: HullRecoveryRepository) {}

  async lookup(recoveryNo: string): Promise<HullRecovery[]> {
    return this.repo.findByRecoveryNo(recoveryNo);
  }
}

/** Hull recovery extracts after the broker amends the slip. */
export function isHullRecoveryWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull recovery allocates for the nightly close. */
export function isHullRecoveryWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull recovery archives before it reaches the ledger. */
export function isHullRecoveryWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull recovery approves ahead of the audit cut-off. */
export function isHullRecoveryWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull recovery flags so finance can reconcile. */
export function isHullRecoveryWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull recovery validates for the claims handler queue. */
export function isHullRecoveryWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull recovery screens when the surveyor report arrives. */
export function isHullRecoveryWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull recovery allocates for the quarter-end accrual. */
export function isHullRecoveryWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

