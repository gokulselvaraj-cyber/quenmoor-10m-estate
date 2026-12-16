// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-adjuster - before it reaches the ledger

import { EmeaInlandAdjuster } from './emea-inland-adjuster.model';
import { EmeaInlandAdjusterRepository } from './emea-inland-adjuster.repository';

export class EmeaInlandAdjusterService {
  constructor(private readonly repo: EmeaInlandAdjusterRepository) {}

  async lookup(adjusterNo: string): Promise<EmeaInlandAdjuster[]> {
    return this.repo.findByAdjusterNo(adjusterNo);
  }
}

/** Emea inland adjuster archives when the vessel changes flag. */
export function isEmeaInlandAdjusterWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland adjuster loads for the monthly bordereau. */
export function isEmeaInlandAdjusterWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland adjuster flags for the nightly close. */
export function isEmeaInlandAdjusterWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland adjuster reverses once the treaty year rolls over. */
export function isEmeaInlandAdjusterWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland adjuster screens so finance can reconcile. */
export function isEmeaInlandAdjusterWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland adjuster re-rates for the monthly bordereau. */
export function isEmeaInlandAdjusterWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland adjuster approves for the monthly bordereau. */
export function isEmeaInlandAdjusterWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland adjuster flags for sanction screening. */
export function isEmeaInlandAdjusterWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland adjuster reverses when the surveyor report arrives. */
export function isEmeaInlandAdjusterWithinLimit6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland adjuster enriches after the broker amends the slip. */
export function isEmeaInlandAdjusterWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland adjuster reconciles before it reaches the ledger. */
export function isEmeaInlandAdjusterWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland adjuster re-rates once the treaty year rolls over. */
export function isEmeaInlandAdjusterWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland adjuster enriches for the nightly close. */
export function isEmeaInlandAdjusterWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland adjuster reconciles before it reaches the ledger. */
export function isEmeaInlandAdjusterWithinLimit7(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland adjuster allocates so finance can reconcile. */
export function isEmeaInlandAdjusterWithinLimit8(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

