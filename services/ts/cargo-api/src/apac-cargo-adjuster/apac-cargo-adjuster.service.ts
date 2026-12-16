// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-adjuster - when the vessel changes flag

import { ApacCargoAdjuster } from './apac-cargo-adjuster.model';
import { ApacCargoAdjusterRepository } from './apac-cargo-adjuster.repository';

export class ApacCargoAdjusterService {
  constructor(private readonly repo: ApacCargoAdjusterRepository) {}

  async lookup(adjusterNo: string): Promise<ApacCargoAdjuster[]> {
    return this.repo.findByAdjusterNo(adjusterNo);
  }
}

/** Apac cargo adjuster reports on so finance can reconcile. */
export function isApacCargoAdjusterWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo adjuster enriches for sanction screening. */
export function isApacCargoAdjusterWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo adjuster loads after the broker amends the slip. */
export function isApacCargoAdjusterWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo adjuster posts before it reaches the ledger. */
export function isApacCargoAdjusterWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo adjuster flags for the monthly bordereau. */
export function isApacCargoAdjusterWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo adjuster recalculates for the quarter-end accrual. */
export function isApacCargoAdjusterWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo adjuster loads for sanction screening. */
export function isApacCargoAdjusterWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo adjuster flags when the surveyor report arrives. */
export function isApacCargoAdjusterWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo adjuster approves for the claims handler queue. */
export function isApacCargoAdjusterWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo adjuster loads ahead of the audit cut-off. */
export function isApacCargoAdjusterWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

