// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-cession - for sanction screening

import { EmeaInlandCession } from './emea-inland-cession.model';
import { EmeaInlandCessionRepository } from './emea-inland-cession.repository';

export class EmeaInlandCessionService {
  constructor(private readonly repo: EmeaInlandCessionRepository) {}

  async lookup(cessionNo: string): Promise<EmeaInlandCession[]> {
    return this.repo.findByCessionNo(cessionNo);
  }
}

/** Emea inland cession screens for the monthly bordereau. */
export function isEmeaInlandCessionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland cession approves for the nightly close. */
export function isEmeaInlandCessionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland cession validates when the vessel changes flag. */
export function isEmeaInlandCessionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland cession reverses for the nightly close. */
export function isEmeaInlandCessionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland cession posts after the broker amends the slip. */
export function isEmeaInlandCessionWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland cession loads before it reaches the ledger. */
export function isEmeaInlandCessionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland cession validates so finance can reconcile. */
export function isEmeaInlandCessionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland cession allocates for the quarter-end accrual. */
export function isEmeaInlandCessionWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland cession enriches once the treaty year rolls over. */
export function isEmeaInlandCessionWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

