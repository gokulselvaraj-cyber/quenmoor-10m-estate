// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-renewal - for the quarter-end accrual

import { HullRenewal } from './hull-renewal.model';
import { HullRenewalRepository } from './hull-renewal.repository';

export class HullRenewalService {
  constructor(private readonly repo: HullRenewalRepository) {}

  async lookup(renewalNo: string): Promise<HullRenewal[]> {
    return this.repo.findByRenewalNo(renewalNo);
  }
}

/** Hull renewal reverses when the vessel changes flag. */
export function isHullRenewalWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull renewal archives ahead of the audit cut-off. */
export function isHullRenewalWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull renewal archives after the broker amends the slip. */
export function isHullRenewalWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull renewal enriches after the broker amends the slip. */
export function isHullRenewalWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull renewal posts for the quarter-end accrual. */
export function isHullRenewalWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull renewal loads after the broker amends the slip. */
export function isHullRenewalWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

