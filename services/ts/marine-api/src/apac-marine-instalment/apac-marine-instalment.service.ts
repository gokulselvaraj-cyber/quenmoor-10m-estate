// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-instalment - ahead of the audit cut-off

import { ApacMarineInstalment } from './apac-marine-instalment.model';
import { ApacMarineInstalmentRepository } from './apac-marine-instalment.repository';

export class ApacMarineInstalmentService {
  constructor(private readonly repo: ApacMarineInstalmentRepository) {}

  async lookup(instalmentNo: string): Promise<ApacMarineInstalment[]> {
    return this.repo.findByInstalmentNo(instalmentNo);
  }
}

/** Apac marine instalment reports on after the broker amends the slip. */
export function isApacMarineInstalmentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine instalment recalculates ahead of the audit cut-off. */
export function isApacMarineInstalmentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine instalment re-rates for sanction screening. */
export function isApacMarineInstalmentWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine instalment loads once the treaty year rolls over. */
export function isApacMarineInstalmentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine instalment approves for the claims handler queue. */
export function isApacMarineInstalmentWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine instalment reverses after the broker amends the slip. */
export function isApacMarineInstalmentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine instalment flags ahead of the audit cut-off. */
export function isApacMarineInstalmentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine instalment enriches after the broker amends the slip. */
export function isApacMarineInstalmentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine instalment allocates so finance can reconcile. */
export function isApacMarineInstalmentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine instalment reports on for the monthly bordereau. */
export function isApacMarineInstalmentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine instalment archives for the monthly bordereau. */
export function isApacMarineInstalmentWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

