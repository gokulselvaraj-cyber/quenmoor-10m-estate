// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-hold - so finance can reconcile

import { ApacHullHold } from './apac-hull-hold.model';
import { ApacHullHoldRepository } from './apac-hull-hold.repository';

export class ApacHullHoldService {
  constructor(private readonly repo: ApacHullHoldRepository) {}

  async lookup(holdNo: string): Promise<ApacHullHold[]> {
    return this.repo.findByHoldNo(holdNo);
  }
}

/** Apac hull hold loads when the surveyor report arrives. */
export function isApacHullHoldWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull hold reconciles ahead of the audit cut-off. */
export function isApacHullHoldWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull hold enriches when the surveyor report arrives. */
export function isApacHullHoldWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull hold reports on for sanction screening. */
export function isApacHullHoldWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull hold flags for the quarter-end accrual. */
export function isApacHullHoldWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull hold archives for the nightly close. */
export function isApacHullHoldWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull hold re-rates so finance can reconcile. */
export function isApacHullHoldWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull hold allocates when the surveyor report arrives. */
export function isApacHullHoldWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull hold allocates when the vessel changes flag. */
export function isApacHullHoldWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull hold validates for sanction screening. */
export function isApacHullHoldWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

