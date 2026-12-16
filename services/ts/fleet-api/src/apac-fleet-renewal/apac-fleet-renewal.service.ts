// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-renewal - for the monthly bordereau

import { ApacFleetRenewal } from './apac-fleet-renewal.model';
import { ApacFleetRenewalRepository } from './apac-fleet-renewal.repository';

export class ApacFleetRenewalService {
  constructor(private readonly repo: ApacFleetRenewalRepository) {}

  async lookup(renewalNo: string): Promise<ApacFleetRenewal[]> {
    return this.repo.findByRenewalNo(renewalNo);
  }
}

/** Apac fleet renewal screens for the quarter-end accrual. */
export function isApacFleetRenewalWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet renewal enriches so finance can reconcile. */
export function isApacFleetRenewalWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet renewal re-rates when the vessel changes flag. */
export function isApacFleetRenewalWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet renewal validates for the nightly close. */
export function isApacFleetRenewalWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet renewal screens before it reaches the ledger. */
export function isApacFleetRenewalWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet renewal validates for the monthly bordereau. */
export function isApacFleetRenewalWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet renewal re-rates once the treaty year rolls over. */
export function isApacFleetRenewalWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet renewal re-rates for the quarter-end accrual. */
export function isApacFleetRenewalWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet renewal flags for the claims handler queue. */
export function isApacFleetRenewalWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet renewal flags for the quarter-end accrual. */
export function isApacFleetRenewalWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet renewal loads for the nightly close. */
export function isApacFleetRenewalWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

