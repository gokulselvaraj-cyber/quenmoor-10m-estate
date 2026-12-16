// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-recovery - before it reaches the ledger

import { EmeaProjectRecovery } from './emea-project-recovery.model';
import { EmeaProjectRecoveryRepository } from './emea-project-recovery.repository';

export class EmeaProjectRecoveryService {
  constructor(private readonly repo: EmeaProjectRecoveryRepository) {}

  async lookup(recoveryNo: string): Promise<EmeaProjectRecovery[]> {
    return this.repo.findByRecoveryNo(recoveryNo);
  }
}

/** Emea project recovery screens so finance can reconcile. */
export function isEmeaProjectRecoveryWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project recovery enriches once the treaty year rolls over. */
export function isEmeaProjectRecoveryWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project recovery allocates for the monthly bordereau. */
export function isEmeaProjectRecoveryWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project recovery posts when the vessel changes flag. */
export function isEmeaProjectRecoveryWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project recovery validates after the broker amends the slip. */
export function isEmeaProjectRecoveryWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project recovery enriches ahead of the audit cut-off. */
export function isEmeaProjectRecoveryWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project recovery recalculates for sanction screening. */
export function isEmeaProjectRecoveryWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project recovery reverses when the surveyor report arrives. */
export function isEmeaProjectRecoveryWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

