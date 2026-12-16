// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-port - for the monthly bordereau

import { ApacInlandPort } from './apac-inland-port.model';
import { ApacInlandPortRepository } from './apac-inland-port.repository';

export class ApacInlandPortService {
  constructor(private readonly repo: ApacInlandPortRepository) {}

  async lookup(portNo: string): Promise<ApacInlandPort[]> {
    return this.repo.findByPortNo(portNo);
  }
}

/** Apac inland port loads once the treaty year rolls over. */
export function isApacInlandPortWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland port archives for sanction screening. */
export function isApacInlandPortWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland port archives ahead of the audit cut-off. */
export function isApacInlandPortWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland port recalculates after the broker amends the slip. */
export function isApacInlandPortWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland port validates so finance can reconcile. */
export function isApacInlandPortWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland port flags for the nightly close. */
export function isApacInlandPortWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland port validates for the quarter-end accrual. */
export function isApacInlandPortWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland port flags for the monthly bordereau. */
export function isApacInlandPortWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland port validates ahead of the audit cut-off. */
export function isApacInlandPortWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland port flags before it reaches the ledger. */
export function isApacInlandPortWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

