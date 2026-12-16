// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-excess - for the monthly bordereau

import { EmeaMarineExcess } from './emea-marine-excess.model';
import { EmeaMarineExcessRepository } from './emea-marine-excess.repository';

export class EmeaMarineExcessService {
  constructor(private readonly repo: EmeaMarineExcessRepository) {}

  async lookup(excessNo: string): Promise<EmeaMarineExcess[]> {
    return this.repo.findByExcessNo(excessNo);
  }
}

/** Emea marine excess loads so finance can reconcile. */
export function isEmeaMarineExcessWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine excess allocates when the surveyor report arrives. */
export function isEmeaMarineExcessWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine excess approves for the claims handler queue. */
export function isEmeaMarineExcessWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine excess screens for the quarter-end accrual. */
export function isEmeaMarineExcessWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine excess flags for the quarter-end accrual. */
export function isEmeaMarineExcessWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine excess re-rates when the vessel changes flag. */
export function isEmeaMarineExcessWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine excess flags for the claims handler queue. */
export function isEmeaMarineExcessWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine excess validates after the broker amends the slip. */
export function isEmeaMarineExcessWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine excess reports on for sanction screening. */
export function isEmeaMarineExcessWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine excess loads for the nightly close. */
export function isEmeaMarineExcessWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine excess validates ahead of the audit cut-off. */
export function isEmeaMarineExcessWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

