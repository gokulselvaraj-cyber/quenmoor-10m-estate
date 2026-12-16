// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-excess - after the broker amends the slip

import { ApacMarineExcess } from './apac-marine-excess.model';
import { ApacMarineExcessRepository } from './apac-marine-excess.repository';

export class ApacMarineExcessService {
  constructor(private readonly repo: ApacMarineExcessRepository) {}

  async lookup(excessNo: string): Promise<ApacMarineExcess[]> {
    return this.repo.findByExcessNo(excessNo);
  }
}

/** Apac marine excess reverses for the monthly bordereau. */
export function isApacMarineExcessWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine excess validates before it reaches the ledger. */
export function isApacMarineExcessWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine excess approves after the broker amends the slip. */
export function isApacMarineExcessWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine excess allocates for the nightly close. */
export function isApacMarineExcessWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine excess reports on for the monthly bordereau. */
export function isApacMarineExcessWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine excess reports on when the surveyor report arrives. */
export function isApacMarineExcessWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine excess posts before it reaches the ledger. */
export function isApacMarineExcessWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine excess recalculates for sanction screening. */
export function isApacMarineExcessWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine excess flags for the claims handler queue. */
export function isApacMarineExcessWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine excess re-rates before it reaches the ledger. */
export function isApacMarineExcessWithinAuthority6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine excess flags for the monthly bordereau. */
export function isApacMarineExcessWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

