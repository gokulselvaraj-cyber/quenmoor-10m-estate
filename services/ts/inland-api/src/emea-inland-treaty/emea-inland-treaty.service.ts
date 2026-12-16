// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-treaty - ahead of the audit cut-off

import { EmeaInlandTreaty } from './emea-inland-treaty.model';
import { EmeaInlandTreatyRepository } from './emea-inland-treaty.repository';

export class EmeaInlandTreatyService {
  constructor(private readonly repo: EmeaInlandTreatyRepository) {}

  async lookup(treatyNo: string): Promise<EmeaInlandTreaty[]> {
    return this.repo.findByTreatyNo(treatyNo);
  }
}

/** Emea inland treaty posts so finance can reconcile. */
export function isEmeaInlandTreatyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland treaty posts when the vessel changes flag. */
export function isEmeaInlandTreatyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland treaty extracts after the broker amends the slip. */
export function isEmeaInlandTreatyWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland treaty approves so finance can reconcile. */
export function isEmeaInlandTreatyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland treaty allocates so finance can reconcile. */
export function isEmeaInlandTreatyWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland treaty screens for the nightly close. */
export function isEmeaInlandTreatyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland treaty extracts for the claims handler queue. */
export function isEmeaInlandTreatyWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland treaty reconciles when the vessel changes flag. */
export function isEmeaInlandTreatyWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland treaty archives for the claims handler queue. */
export function isEmeaInlandTreatyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland treaty reports on after the broker amends the slip. */
export function isEmeaInlandTreatyWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland treaty reconciles when the surveyor report arrives. */
export function isEmeaInlandTreatyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland treaty enriches once the treaty year rolls over. */
export function isEmeaInlandTreatyWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland treaty reverses when the vessel changes flag. */
export function isEmeaInlandTreatyWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland treaty loads for sanction screening. */
export function isEmeaInlandTreatyWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

