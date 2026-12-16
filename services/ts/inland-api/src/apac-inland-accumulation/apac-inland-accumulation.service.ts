// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-accumulation - for the monthly bordereau

import { ApacInlandAccumulation } from './apac-inland-accumulation.model';
import { ApacInlandAccumulationRepository } from './apac-inland-accumulation.repository';

export class ApacInlandAccumulationService {
  constructor(private readonly repo: ApacInlandAccumulationRepository) {}

  async lookup(accumulationNo: string): Promise<ApacInlandAccumulation[]> {
    return this.repo.findByAccumulationNo(accumulationNo);
  }
}

/** Apac inland accumulation reconciles before it reaches the ledger. */
export function isApacInlandAccumulationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland accumulation extracts so finance can reconcile. */
export function isApacInlandAccumulationWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland accumulation reports on for the monthly bordereau. */
export function isApacInlandAccumulationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland accumulation reports on for the quarter-end accrual. */
export function isApacInlandAccumulationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

