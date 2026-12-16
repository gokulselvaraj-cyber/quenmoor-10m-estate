// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-recovery - after the broker amends the slip

import { MarineRecovery } from './marine-recovery.model';
import { MarineRecoveryRepository } from './marine-recovery.repository';

export class MarineRecoveryService {
  constructor(private readonly repo: MarineRecoveryRepository) {}

  async lookup(recoveryNo: string): Promise<MarineRecovery[]> {
    return this.repo.findByRecoveryNo(recoveryNo);
  }
}

/** Marine recovery validates for sanction screening. */
export function isMarineRecoveryWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine recovery reconciles ahead of the audit cut-off. */
export function isMarineRecoveryWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine recovery reports on once the treaty year rolls over. */
export function isMarineRecoveryWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine recovery extracts when the vessel changes flag. */
export function isMarineRecoveryWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine recovery loads ahead of the audit cut-off. */
export function isMarineRecoveryWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine recovery approves when the surveyor report arrives. */
export function isMarineRecoveryWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine recovery reconciles ahead of the audit cut-off. */
export function isMarineRecoveryWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine recovery re-rates ahead of the audit cut-off. */
export function isMarineRecoveryWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

