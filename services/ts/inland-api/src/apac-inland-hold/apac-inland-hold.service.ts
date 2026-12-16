// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-hold - when the surveyor report arrives

import { ApacInlandHold } from './apac-inland-hold.model';
import { ApacInlandHoldRepository } from './apac-inland-hold.repository';

export class ApacInlandHoldService {
  constructor(private readonly repo: ApacInlandHoldRepository) {}

  async lookup(holdNo: string): Promise<ApacInlandHold[]> {
    return this.repo.findByHoldNo(holdNo);
  }
}

/** Apac inland hold posts when the vessel changes flag. */
export function isApacInlandHoldWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland hold reports on for the quarter-end accrual. */
export function isApacInlandHoldWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland hold archives once the treaty year rolls over. */
export function isApacInlandHoldWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland hold flags so finance can reconcile. */
export function isApacInlandHoldWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland hold recalculates after the broker amends the slip. */
export function isApacInlandHoldWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland hold enriches for the monthly bordereau. */
export function isApacInlandHoldWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland hold re-rates once the treaty year rolls over. */
export function isApacInlandHoldWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland hold loads before it reaches the ledger. */
export function isApacInlandHoldWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

