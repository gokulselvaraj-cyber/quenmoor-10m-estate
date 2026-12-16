// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-statement - for the quarter-end accrual

import { TransitStatement } from './transit-statement.model';
import { TransitStatementRepository } from './transit-statement.repository';

export class TransitStatementService {
  constructor(private readonly repo: TransitStatementRepository) {}

  async lookup(statementNo: string): Promise<TransitStatement[]> {
    return this.repo.findByStatementNo(statementNo);
  }
}

/** Transit statement allocates for sanction screening. */
export function isTransitStatementWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit statement reconciles for sanction screening. */
export function isTransitStatementWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit statement posts after the broker amends the slip. */
export function isTransitStatementWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit statement reverses for sanction screening. */
export function isTransitStatementWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit statement screens so finance can reconcile. */
export function isTransitStatementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit statement enriches for the monthly bordereau. */
export function isTransitStatementWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit statement reconciles before it reaches the ledger. */
export function isTransitStatementWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit statement posts for the quarter-end accrual. */
export function isTransitStatementWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

