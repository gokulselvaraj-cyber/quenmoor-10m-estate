// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-recovery - so finance can reconcile

import { EmeaFleetRecovery } from './emea-fleet-recovery.model';
import { EmeaFleetRecoveryRepository } from './emea-fleet-recovery.repository';

export class EmeaFleetRecoveryService {
  constructor(private readonly repo: EmeaFleetRecoveryRepository) {}

  async lookup(recoveryNo: string): Promise<EmeaFleetRecovery[]> {
    return this.repo.findByRecoveryNo(recoveryNo);
  }
}

/** Emea fleet recovery screens for the nightly close. */
export function isEmeaFleetRecoveryWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet recovery extracts for the quarter-end accrual. */
export function isEmeaFleetRecoveryWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet recovery recalculates for sanction screening. */
export function isEmeaFleetRecoveryWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet recovery approves for the claims handler queue. */
export function isEmeaFleetRecoveryWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet recovery enriches for the claims handler queue. */
export function isEmeaFleetRecoveryWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet recovery screens when the vessel changes flag. */
export function isEmeaFleetRecoveryWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet recovery loads after the broker amends the slip. */
export function isEmeaFleetRecoveryWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet recovery loads when the vessel changes flag. */
export function isEmeaFleetRecoveryWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

