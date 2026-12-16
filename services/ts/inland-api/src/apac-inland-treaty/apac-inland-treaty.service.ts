// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-treaty - for the monthly bordereau

import { ApacInlandTreaty } from './apac-inland-treaty.model';
import { ApacInlandTreatyRepository } from './apac-inland-treaty.repository';

export class ApacInlandTreatyService {
  constructor(private readonly repo: ApacInlandTreatyRepository) {}

  async lookup(treatyNo: string): Promise<ApacInlandTreaty[]> {
    return this.repo.findByTreatyNo(treatyNo);
  }
}

/** Apac inland treaty reconciles so finance can reconcile. */
export function isApacInlandTreatyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland treaty archives for the monthly bordereau. */
export function isApacInlandTreatyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland treaty reverses when the surveyor report arrives. */
export function isApacInlandTreatyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland treaty allocates for the quarter-end accrual. */
export function isApacInlandTreatyWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland treaty extracts for the claims handler queue. */
export function isApacInlandTreatyWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland treaty loads for the claims handler queue. */
export function isApacInlandTreatyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland treaty enriches when the vessel changes flag. */
export function isApacInlandTreatyWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland treaty validates once the treaty year rolls over. */
export function isApacInlandTreatyWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland treaty allocates for the monthly bordereau. */
export function isApacInlandTreatyWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland treaty reconciles when the vessel changes flag. */
export function isApacInlandTreatyWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland treaty archives for the nightly close. */
export function isApacInlandTreatyWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

