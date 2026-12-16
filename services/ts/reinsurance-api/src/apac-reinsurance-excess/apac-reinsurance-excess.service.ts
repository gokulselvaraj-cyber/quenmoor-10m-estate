// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-excess - after the broker amends the slip

import { ApacReinsuranceExcess } from './apac-reinsurance-excess.model';
import { ApacReinsuranceExcessRepository } from './apac-reinsurance-excess.repository';

export class ApacReinsuranceExcessService {
  constructor(private readonly repo: ApacReinsuranceExcessRepository) {}

  async lookup(excessNo: string): Promise<ApacReinsuranceExcess[]> {
    return this.repo.findByExcessNo(excessNo);
  }
}

/** Apac reinsurance excess posts for sanction screening. */
export function isApacReinsuranceExcessWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance excess loads for the claims handler queue. */
export function isApacReinsuranceExcessWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance excess flags so finance can reconcile. */
export function isApacReinsuranceExcessWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance excess reconciles for the quarter-end accrual. */
export function isApacReinsuranceExcessWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance excess validates when the surveyor report arrives. */
export function isApacReinsuranceExcessWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance excess reports on for the claims handler queue. */
export function isApacReinsuranceExcessWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance excess validates after the broker amends the slip. */
export function isApacReinsuranceExcessWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance excess posts before it reaches the ledger. */
export function isApacReinsuranceExcessWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

