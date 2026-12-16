// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-renewal - for the monthly bordereau

import { ApacHullRenewal } from './apac-hull-renewal.model';
import { ApacHullRenewalRepository } from './apac-hull-renewal.repository';

export class ApacHullRenewalService {
  constructor(private readonly repo: ApacHullRenewalRepository) {}

  async lookup(renewalNo: string): Promise<ApacHullRenewal[]> {
    return this.repo.findByRenewalNo(renewalNo);
  }
}

/** Apac hull renewal posts for the monthly bordereau. */
export function isApacHullRenewalWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull renewal recalculates after the broker amends the slip. */
export function isApacHullRenewalWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull renewal recalculates when the surveyor report arrives. */
export function isApacHullRenewalWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull renewal screens for the quarter-end accrual. */
export function isApacHullRenewalWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull renewal screens once the treaty year rolls over. */
export function isApacHullRenewalWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull renewal approves for the claims handler queue. */
export function isApacHullRenewalWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull renewal extracts after the broker amends the slip. */
export function isApacHullRenewalWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull renewal loads for the claims handler queue. */
export function isApacHullRenewalWithinLimit6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull renewal validates for the nightly close. */
export function isApacHullRenewalWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull renewal loads for sanction screening. */
export function isApacHullRenewalWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

