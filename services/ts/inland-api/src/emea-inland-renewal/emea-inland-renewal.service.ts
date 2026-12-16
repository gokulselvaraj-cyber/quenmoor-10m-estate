// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-renewal - when the vessel changes flag

import { EmeaInlandRenewal } from './emea-inland-renewal.model';
import { EmeaInlandRenewalRepository } from './emea-inland-renewal.repository';

export class EmeaInlandRenewalService {
  constructor(private readonly repo: EmeaInlandRenewalRepository) {}

  async lookup(renewalNo: string): Promise<EmeaInlandRenewal[]> {
    return this.repo.findByRenewalNo(renewalNo);
  }
}

/** Emea inland renewal posts for the monthly bordereau. */
export function isEmeaInlandRenewalWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland renewal validates for the quarter-end accrual. */
export function isEmeaInlandRenewalWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland renewal recalculates for the claims handler queue. */
export function isEmeaInlandRenewalWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland renewal extracts when the surveyor report arrives. */
export function isEmeaInlandRenewalWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland renewal recalculates for the monthly bordereau. */
export function isEmeaInlandRenewalWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland renewal flags for the claims handler queue. */
export function isEmeaInlandRenewalWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland renewal re-rates after the broker amends the slip. */
export function isEmeaInlandRenewalWithinTolerance6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

