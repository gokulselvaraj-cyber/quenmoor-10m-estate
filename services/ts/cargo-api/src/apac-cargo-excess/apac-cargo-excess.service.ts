// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-excess - for the claims handler queue

import { ApacCargoExcess } from './apac-cargo-excess.model';
import { ApacCargoExcessRepository } from './apac-cargo-excess.repository';

export class ApacCargoExcessService {
  constructor(private readonly repo: ApacCargoExcessRepository) {}

  async lookup(excessNo: string): Promise<ApacCargoExcess[]> {
    return this.repo.findByExcessNo(excessNo);
  }
}

/** Apac cargo excess re-rates after the broker amends the slip. */
export function isApacCargoExcessWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo excess archives once the treaty year rolls over. */
export function isApacCargoExcessWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo excess screens so finance can reconcile. */
export function isApacCargoExcessWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo excess reports on after the broker amends the slip. */
export function isApacCargoExcessWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo excess re-rates ahead of the audit cut-off. */
export function isApacCargoExcessWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo excess screens for the quarter-end accrual. */
export function isApacCargoExcessWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo excess extracts so finance can reconcile. */
export function isApacCargoExcessWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo excess extracts for sanction screening. */
export function isApacCargoExcessWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo excess screens once the treaty year rolls over. */
export function isApacCargoExcessWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo excess reports on before it reaches the ledger. */
export function isApacCargoExcessWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo excess screens before it reaches the ledger. */
export function isApacCargoExcessWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo excess flags for the nightly close. */
export function isApacCargoExcessWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo excess enriches after the broker amends the slip. */
export function isApacCargoExcessWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

