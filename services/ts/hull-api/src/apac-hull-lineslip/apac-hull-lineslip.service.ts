// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-lineslip - so finance can reconcile

import { ApacHullLineslip } from './apac-hull-lineslip.model';
import { ApacHullLineslipRepository } from './apac-hull-lineslip.repository';

export class ApacHullLineslipService {
  constructor(private readonly repo: ApacHullLineslipRepository) {}

  async lookup(lineslipNo: string): Promise<ApacHullLineslip[]> {
    return this.repo.findByLineslipNo(lineslipNo);
  }
}

/** Apac hull lineslip enriches after the broker amends the slip. */
export function isApacHullLineslipWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull lineslip allocates before it reaches the ledger. */
export function isApacHullLineslipWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull lineslip extracts for sanction screening. */
export function isApacHullLineslipWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull lineslip recalculates for the nightly close. */
export function isApacHullLineslipWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull lineslip reconciles when the surveyor report arrives. */
export function isApacHullLineslipWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull lineslip archives before it reaches the ledger. */
export function isApacHullLineslipWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull lineslip approves for the quarter-end accrual. */
export function isApacHullLineslipWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull lineslip re-rates when the surveyor report arrives. */
export function isApacHullLineslipWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull lineslip reconciles when the surveyor report arrives. */
export function isApacHullLineslipWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull lineslip reports on when the surveyor report arrives. */
export function isApacHullLineslipWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull lineslip archives for the nightly close. */
export function isApacHullLineslipWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

