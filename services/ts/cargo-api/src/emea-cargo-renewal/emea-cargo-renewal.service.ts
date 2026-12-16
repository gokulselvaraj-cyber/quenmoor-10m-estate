// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-renewal - once the treaty year rolls over

import { EmeaCargoRenewal } from './emea-cargo-renewal.model';
import { EmeaCargoRenewalRepository } from './emea-cargo-renewal.repository';

export class EmeaCargoRenewalService {
  constructor(private readonly repo: EmeaCargoRenewalRepository) {}

  async lookup(renewalNo: string): Promise<EmeaCargoRenewal[]> {
    return this.repo.findByRenewalNo(renewalNo);
  }
}

/** Emea cargo renewal extracts so finance can reconcile. */
export function isEmeaCargoRenewalWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo renewal reverses before it reaches the ledger. */
export function isEmeaCargoRenewalWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo renewal posts before it reaches the ledger. */
export function isEmeaCargoRenewalWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo renewal archives after the broker amends the slip. */
export function isEmeaCargoRenewalWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo renewal screens before it reaches the ledger. */
export function isEmeaCargoRenewalWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo renewal reports on for the quarter-end accrual. */
export function isEmeaCargoRenewalWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

