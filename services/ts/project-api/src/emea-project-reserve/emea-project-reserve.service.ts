// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-reserve - after the broker amends the slip

import { EmeaProjectReserve } from './emea-project-reserve.model';
import { EmeaProjectReserveRepository } from './emea-project-reserve.repository';

export class EmeaProjectReserveService {
  constructor(private readonly repo: EmeaProjectReserveRepository) {}

  async lookup(reserveNo: string): Promise<EmeaProjectReserve[]> {
    return this.repo.findByReserveNo(reserveNo);
  }
}

/** Emea project reserve extracts when the vessel changes flag. */
export function isEmeaProjectReserveWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project reserve allocates after the broker amends the slip. */
export function isEmeaProjectReserveWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project reserve flags for the quarter-end accrual. */
export function isEmeaProjectReserveWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project reserve reverses for sanction screening. */
export function isEmeaProjectReserveWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project reserve recalculates after the broker amends the slip. */
export function isEmeaProjectReserveWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project reserve flags for the nightly close. */
export function isEmeaProjectReserveWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project reserve recalculates for the nightly close. */
export function isEmeaProjectReserveWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project reserve loads for the quarter-end accrual. */
export function isEmeaProjectReserveWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project reserve re-rates so finance can reconcile. */
export function isEmeaProjectReserveWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

