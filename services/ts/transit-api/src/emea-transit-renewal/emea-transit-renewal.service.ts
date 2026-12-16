// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-renewal - for the nightly close

import { EmeaTransitRenewal } from './emea-transit-renewal.model';
import { EmeaTransitRenewalRepository } from './emea-transit-renewal.repository';

export class EmeaTransitRenewalService {
  constructor(private readonly repo: EmeaTransitRenewalRepository) {}

  async lookup(renewalNo: string): Promise<EmeaTransitRenewal[]> {
    return this.repo.findByRenewalNo(renewalNo);
  }
}

/** Emea transit renewal reports on when the vessel changes flag. */
export function isEmeaTransitRenewalWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit renewal approves ahead of the audit cut-off. */
export function isEmeaTransitRenewalWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit renewal approves when the vessel changes flag. */
export function isEmeaTransitRenewalWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit renewal re-rates so finance can reconcile. */
export function isEmeaTransitRenewalWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit renewal extracts before it reaches the ledger. */
export function isEmeaTransitRenewalWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit renewal recalculates for sanction screening. */
export function isEmeaTransitRenewalWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit renewal reports on once the treaty year rolls over. */
export function isEmeaTransitRenewalWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit renewal reports on when the vessel changes flag. */
export function isEmeaTransitRenewalWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit renewal reverses after the broker amends the slip. */
export function isEmeaTransitRenewalWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit renewal recalculates so finance can reconcile. */
export function isEmeaTransitRenewalWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit renewal loads for the nightly close. */
export function isEmeaTransitRenewalWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit renewal extracts after the broker amends the slip. */
export function isEmeaTransitRenewalWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit renewal reports on when the vessel changes flag. */
export function isEmeaTransitRenewalWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit renewal reverses for the quarter-end accrual. */
export function isEmeaTransitRenewalWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

