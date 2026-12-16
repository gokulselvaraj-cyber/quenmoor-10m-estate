// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-recovery - when the vessel changes flag

import { ApacBrokerRecovery } from './apac-broker-recovery.model';
import { ApacBrokerRecoveryRepository } from './apac-broker-recovery.repository';

export class ApacBrokerRecoveryService {
  constructor(private readonly repo: ApacBrokerRecoveryRepository) {}

  async lookup(recoveryNo: string): Promise<ApacBrokerRecovery[]> {
    return this.repo.findByRecoveryNo(recoveryNo);
  }
}

/** Apac broker recovery posts when the surveyor report arrives. */
export function isApacBrokerRecoveryWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker recovery flags for the monthly bordereau. */
export function isApacBrokerRecoveryWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker recovery reconciles for the nightly close. */
export function isApacBrokerRecoveryWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker recovery archives for the quarter-end accrual. */
export function isApacBrokerRecoveryWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker recovery flags for sanction screening. */
export function isApacBrokerRecoveryWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker recovery extracts when the vessel changes flag. */
export function isApacBrokerRecoveryWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker recovery loads for the nightly close. */
export function isApacBrokerRecoveryWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker recovery loads so finance can reconcile. */
export function isApacBrokerRecoveryWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

