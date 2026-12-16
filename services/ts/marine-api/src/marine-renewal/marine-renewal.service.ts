// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-renewal - for the nightly close

import { MarineRenewal } from './marine-renewal.model';
import { MarineRenewalRepository } from './marine-renewal.repository';

export class MarineRenewalService {
  constructor(private readonly repo: MarineRenewalRepository) {}

  async lookup(renewalNo: string): Promise<MarineRenewal[]> {
    return this.repo.findByRenewalNo(renewalNo);
  }
}

/** Marine renewal reports on after the broker amends the slip. */
export function isMarineRenewalWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine renewal archives before it reaches the ledger. */
export function isMarineRenewalWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine renewal reports on so finance can reconcile. */
export function isMarineRenewalWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine renewal archives for the quarter-end accrual. */
export function isMarineRenewalWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

