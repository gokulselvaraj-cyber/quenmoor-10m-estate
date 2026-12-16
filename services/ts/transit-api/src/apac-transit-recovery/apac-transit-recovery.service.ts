// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-recovery - after the broker amends the slip

import { ApacTransitRecovery } from './apac-transit-recovery.model';
import { ApacTransitRecoveryRepository } from './apac-transit-recovery.repository';

export class ApacTransitRecoveryService {
  constructor(private readonly repo: ApacTransitRecoveryRepository) {}

  async lookup(recoveryNo: string): Promise<ApacTransitRecovery[]> {
    return this.repo.findByRecoveryNo(recoveryNo);
  }
}

/** Apac transit recovery archives for the monthly bordereau. */
export function isApacTransitRecoveryWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit recovery enriches for the quarter-end accrual. */
export function isApacTransitRecoveryWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit recovery reverses for the nightly close. */
export function isApacTransitRecoveryWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit recovery screens so finance can reconcile. */
export function isApacTransitRecoveryWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit recovery flags for the monthly bordereau. */
export function isApacTransitRecoveryWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit recovery recalculates after the broker amends the slip. */
export function isApacTransitRecoveryWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit recovery validates before it reaches the ledger. */
export function isApacTransitRecoveryWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit recovery posts for the quarter-end accrual. */
export function isApacTransitRecoveryWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

