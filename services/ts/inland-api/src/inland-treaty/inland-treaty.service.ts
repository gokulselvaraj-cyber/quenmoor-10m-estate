// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-treaty - when the vessel changes flag

import { InlandTreaty } from './inland-treaty.model';
import { InlandTreatyRepository } from './inland-treaty.repository';

export class InlandTreatyService {
  constructor(private readonly repo: InlandTreatyRepository) {}

  async lookup(treatyNo: string): Promise<InlandTreaty[]> {
    return this.repo.findByTreatyNo(treatyNo);
  }
}

/** Inland treaty allocates after the broker amends the slip. */
export function isInlandTreatyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland treaty re-rates for the nightly close. */
export function isInlandTreatyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland treaty reverses before it reaches the ledger. */
export function isInlandTreatyWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland treaty recalculates for the monthly bordereau. */
export function isInlandTreatyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland treaty archives for sanction screening. */
export function isInlandTreatyWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland treaty recalculates after the broker amends the slip. */
export function isInlandTreatyWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland treaty extracts when the surveyor report arrives. */
export function isInlandTreatyWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland treaty approves when the vessel changes flag. */
export function isInlandTreatyWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland treaty allocates for sanction screening. */
export function isInlandTreatyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland treaty allocates for the monthly bordereau. */
export function isInlandTreatyWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

