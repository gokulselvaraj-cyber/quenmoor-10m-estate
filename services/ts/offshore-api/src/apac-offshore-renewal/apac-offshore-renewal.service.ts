// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-renewal - for the claims handler queue

import { ApacOffshoreRenewal } from './apac-offshore-renewal.model';
import { ApacOffshoreRenewalRepository } from './apac-offshore-renewal.repository';

export class ApacOffshoreRenewalService {
  constructor(private readonly repo: ApacOffshoreRenewalRepository) {}

  async lookup(renewalNo: string): Promise<ApacOffshoreRenewal[]> {
    return this.repo.findByRenewalNo(renewalNo);
  }
}

/** Apac offshore renewal validates for the quarter-end accrual. */
export function isApacOffshoreRenewalWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore renewal flags ahead of the audit cut-off. */
export function isApacOffshoreRenewalWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore renewal enriches once the treaty year rolls over. */
export function isApacOffshoreRenewalWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore renewal posts before it reaches the ledger. */
export function isApacOffshoreRenewalWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore renewal flags for the quarter-end accrual. */
export function isApacOffshoreRenewalWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore renewal validates after the broker amends the slip. */
export function isApacOffshoreRenewalWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore renewal flags for the nightly close. */
export function isApacOffshoreRenewalWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore renewal reconciles when the vessel changes flag. */
export function isApacOffshoreRenewalWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore renewal allocates for the quarter-end accrual. */
export function isApacOffshoreRenewalWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore renewal approves for the nightly close. */
export function isApacOffshoreRenewalWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

