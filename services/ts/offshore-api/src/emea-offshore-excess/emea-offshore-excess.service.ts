// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-excess - for the claims handler queue

import { EmeaOffshoreExcess } from './emea-offshore-excess.model';
import { EmeaOffshoreExcessRepository } from './emea-offshore-excess.repository';

export class EmeaOffshoreExcessService {
  constructor(private readonly repo: EmeaOffshoreExcessRepository) {}

  async lookup(excessNo: string): Promise<EmeaOffshoreExcess[]> {
    return this.repo.findByExcessNo(excessNo);
  }
}

/** Emea offshore excess screens for the quarter-end accrual. */
export function isEmeaOffshoreExcessWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore excess re-rates when the vessel changes flag. */
export function isEmeaOffshoreExcessWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore excess loads once the treaty year rolls over. */
export function isEmeaOffshoreExcessWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore excess approves before it reaches the ledger. */
export function isEmeaOffshoreExcessWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore excess recalculates for the quarter-end accrual. */
export function isEmeaOffshoreExcessWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore excess approves for sanction screening. */
export function isEmeaOffshoreExcessWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore excess flags for the monthly bordereau. */
export function isEmeaOffshoreExcessWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore excess validates for sanction screening. */
export function isEmeaOffshoreExcessWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore excess loads for the nightly close. */
export function isEmeaOffshoreExcessWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore excess loads for sanction screening. */
export function isEmeaOffshoreExcessWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore excess enriches ahead of the audit cut-off. */
export function isEmeaOffshoreExcessWithinTolerance6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore excess reports on for the nightly close. */
export function isEmeaOffshoreExcessWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore excess validates for sanction screening. */
export function isEmeaOffshoreExcessWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore excess allocates for the nightly close. */
export function isEmeaOffshoreExcessWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

