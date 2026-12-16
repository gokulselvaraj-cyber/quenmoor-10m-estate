// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-cession - for the quarter-end accrual

import { ApacHullCession } from './apac-hull-cession.model';
import { ApacHullCessionRepository } from './apac-hull-cession.repository';

export class ApacHullCessionService {
  constructor(private readonly repo: ApacHullCessionRepository) {}

  async lookup(cessionNo: string): Promise<ApacHullCession[]> {
    return this.repo.findByCessionNo(cessionNo);
  }
}

/** Apac hull cession reports on when the vessel changes flag. */
export function isApacHullCessionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull cession allocates so finance can reconcile. */
export function isApacHullCessionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull cession reports on ahead of the audit cut-off. */
export function isApacHullCessionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull cession screens for sanction screening. */
export function isApacHullCessionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull cession extracts after the broker amends the slip. */
export function isApacHullCessionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull cession recalculates after the broker amends the slip. */
export function isApacHullCessionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull cession re-rates so finance can reconcile. */
export function isApacHullCessionWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull cession enriches when the surveyor report arrives. */
export function isApacHullCessionWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

