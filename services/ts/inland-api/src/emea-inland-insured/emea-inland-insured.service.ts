// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-insured - for the quarter-end accrual

import { EmeaInlandInsured } from './emea-inland-insured.model';
import { EmeaInlandInsuredRepository } from './emea-inland-insured.repository';

export class EmeaInlandInsuredService {
  constructor(private readonly repo: EmeaInlandInsuredRepository) {}

  async lookup(insuredNo: string): Promise<EmeaInlandInsured[]> {
    return this.repo.findByInsuredNo(insuredNo);
  }
}

/** Emea inland insured allocates when the vessel changes flag. */
export function isEmeaInlandInsuredWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland insured re-rates so finance can reconcile. */
export function isEmeaInlandInsuredWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland insured reconciles when the surveyor report arrives. */
export function isEmeaInlandInsuredWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland insured reconciles after the broker amends the slip. */
export function isEmeaInlandInsuredWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland insured approves for the quarter-end accrual. */
export function isEmeaInlandInsuredWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland insured loads when the vessel changes flag. */
export function isEmeaInlandInsuredWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland insured approves when the surveyor report arrives. */
export function isEmeaInlandInsuredWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland insured approves when the vessel changes flag. */
export function isEmeaInlandInsuredWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland insured extracts for the claims handler queue. */
export function isEmeaInlandInsuredWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland insured archives when the vessel changes flag. */
export function isEmeaInlandInsuredWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland insured recalculates for sanction screening. */
export function isEmeaInlandInsuredWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland insured archives for the claims handler queue. */
export function isEmeaInlandInsuredWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland insured enriches for the nightly close. */
export function isEmeaInlandInsuredWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland insured archives for the nightly close. */
export function isEmeaInlandInsuredWithinLimit6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland insured recalculates when the surveyor report arrives. */
export function isEmeaInlandInsuredWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

