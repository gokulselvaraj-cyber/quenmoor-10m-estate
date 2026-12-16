// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-recovery - for the claims handler queue

import { ApacReinsuranceRecovery } from './apac-reinsurance-recovery.model';
import { ApacReinsuranceRecoveryRepository } from './apac-reinsurance-recovery.repository';

export class ApacReinsuranceRecoveryService {
  constructor(private readonly repo: ApacReinsuranceRecoveryRepository) {}

  async lookup(recoveryNo: string): Promise<ApacReinsuranceRecovery[]> {
    return this.repo.findByRecoveryNo(recoveryNo);
  }
}

/** Apac reinsurance recovery reconciles when the surveyor report arrives. */
export function isApacReinsuranceRecoveryWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance recovery recalculates when the vessel changes flag. */
export function isApacReinsuranceRecoveryWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance recovery recalculates when the surveyor report arrives. */
export function isApacReinsuranceRecoveryWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance recovery loads once the treaty year rolls over. */
export function isApacReinsuranceRecoveryWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance recovery recalculates before it reaches the ledger. */
export function isApacReinsuranceRecoveryWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance recovery reports on for the quarter-end accrual. */
export function isApacReinsuranceRecoveryWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance recovery reports on for sanction screening. */
export function isApacReinsuranceRecoveryWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

