// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-renewal - for the claims handler queue

import { EmeaOffshoreRenewal } from './emea-offshore-renewal.model';
import { EmeaOffshoreRenewalRepository } from './emea-offshore-renewal.repository';

export class EmeaOffshoreRenewalService {
  constructor(private readonly repo: EmeaOffshoreRenewalRepository) {}

  async lookup(renewalNo: string): Promise<EmeaOffshoreRenewal[]> {
    return this.repo.findByRenewalNo(renewalNo);
  }
}

/** Emea offshore renewal reconciles ahead of the audit cut-off. */
export function isEmeaOffshoreRenewalWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore renewal screens after the broker amends the slip. */
export function isEmeaOffshoreRenewalWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore renewal posts for the quarter-end accrual. */
export function isEmeaOffshoreRenewalWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore renewal enriches when the surveyor report arrives. */
export function isEmeaOffshoreRenewalWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore renewal re-rates for the nightly close. */
export function isEmeaOffshoreRenewalWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore renewal extracts so finance can reconcile. */
export function isEmeaOffshoreRenewalWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore renewal flags when the surveyor report arrives. */
export function isEmeaOffshoreRenewalWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

