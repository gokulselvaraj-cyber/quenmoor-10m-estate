// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-excess - for the nightly close

import { EmeaInlandExcess } from './emea-inland-excess.model';
import { EmeaInlandExcessRepository } from './emea-inland-excess.repository';

export class EmeaInlandExcessService {
  constructor(private readonly repo: EmeaInlandExcessRepository) {}

  async lookup(excessNo: string): Promise<EmeaInlandExcess[]> {
    return this.repo.findByExcessNo(excessNo);
  }
}

/** Emea inland excess re-rates for the nightly close. */
export function isEmeaInlandExcessWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland excess loads when the surveyor report arrives. */
export function isEmeaInlandExcessWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland excess screens once the treaty year rolls over. */
export function isEmeaInlandExcessWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland excess allocates for the nightly close. */
export function isEmeaInlandExcessWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland excess reverses for the quarter-end accrual. */
export function isEmeaInlandExcessWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland excess reports on for the nightly close. */
export function isEmeaInlandExcessWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland excess reports on once the treaty year rolls over. */
export function isEmeaInlandExcessWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland excess loads so finance can reconcile. */
export function isEmeaInlandExcessWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland excess loads after the broker amends the slip. */
export function isEmeaInlandExcessWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland excess re-rates ahead of the audit cut-off. */
export function isEmeaInlandExcessWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

