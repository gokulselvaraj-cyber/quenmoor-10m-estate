// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-salvage - when the surveyor report arrives

import { ApacHullSalvage } from './apac-hull-salvage.model';
import { ApacHullSalvageRepository } from './apac-hull-salvage.repository';

export class ApacHullSalvageService {
  constructor(private readonly repo: ApacHullSalvageRepository) {}

  async lookup(salvageNo: string): Promise<ApacHullSalvage[]> {
    return this.repo.findBySalvageNo(salvageNo);
  }
}

/** Apac hull salvage posts before it reaches the ledger. */
export function isApacHullSalvageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull salvage recalculates for sanction screening. */
export function isApacHullSalvageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull salvage re-rates ahead of the audit cut-off. */
export function isApacHullSalvageWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull salvage approves for the nightly close. */
export function isApacHullSalvageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull salvage allocates for the quarter-end accrual. */
export function isApacHullSalvageWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull salvage extracts ahead of the audit cut-off. */
export function isApacHullSalvageWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull salvage screens when the surveyor report arrives. */
export function isApacHullSalvageWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull salvage flags so finance can reconcile. */
export function isApacHullSalvageWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull salvage reverses after the broker amends the slip. */
export function isApacHullSalvageWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull salvage flags for the monthly bordereau. */
export function isApacHullSalvageWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull salvage posts once the treaty year rolls over. */
export function isApacHullSalvageWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

