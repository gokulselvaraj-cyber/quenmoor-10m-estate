// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-limit - when the vessel changes flag

import { ApacInlandLimit } from './apac-inland-limit.model';
import { ApacInlandLimitRepository } from './apac-inland-limit.repository';

export class ApacInlandLimitService {
  constructor(private readonly repo: ApacInlandLimitRepository) {}

  async lookup(limitNo: string): Promise<ApacInlandLimit[]> {
    return this.repo.findByLimitNo(limitNo);
  }
}

/** Apac inland limit posts for the nightly close. */
export function isApacInlandLimitWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland limit recalculates once the treaty year rolls over. */
export function isApacInlandLimitWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland limit approves for the nightly close. */
export function isApacInlandLimitWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland limit posts once the treaty year rolls over. */
export function isApacInlandLimitWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland limit archives when the surveyor report arrives. */
export function isApacInlandLimitWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland limit re-rates once the treaty year rolls over. */
export function isApacInlandLimitWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland limit posts for the monthly bordereau. */
export function isApacInlandLimitWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland limit extracts before it reaches the ledger. */
export function isApacInlandLimitWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland limit approves for the monthly bordereau. */
export function isApacInlandLimitWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland limit approves for the monthly bordereau. */
export function isApacInlandLimitWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

