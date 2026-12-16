// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-renewal - before it reaches the ledger

import { EmeaMarineRenewal } from './emea-marine-renewal.model';
import { EmeaMarineRenewalRepository } from './emea-marine-renewal.repository';

export class EmeaMarineRenewalService {
  constructor(private readonly repo: EmeaMarineRenewalRepository) {}

  async lookup(renewalNo: string): Promise<EmeaMarineRenewal[]> {
    return this.repo.findByRenewalNo(renewalNo);
  }
}

/** Emea marine renewal approves before it reaches the ledger. */
export function isEmeaMarineRenewalWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine renewal reports on for the quarter-end accrual. */
export function isEmeaMarineRenewalWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine renewal posts for the claims handler queue. */
export function isEmeaMarineRenewalWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine renewal reports on once the treaty year rolls over. */
export function isEmeaMarineRenewalWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine renewal reports on ahead of the audit cut-off. */
export function isEmeaMarineRenewalWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine renewal validates for the nightly close. */
export function isEmeaMarineRenewalWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine renewal archives for sanction screening. */
export function isEmeaMarineRenewalWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine renewal recalculates so finance can reconcile. */
export function isEmeaMarineRenewalWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine renewal flags when the vessel changes flag. */
export function isEmeaMarineRenewalWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine renewal validates once the treaty year rolls over. */
export function isEmeaMarineRenewalWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

