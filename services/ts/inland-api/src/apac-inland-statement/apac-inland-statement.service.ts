// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-statement - when the vessel changes flag

import { ApacInlandStatement } from './apac-inland-statement.model';
import { ApacInlandStatementRepository } from './apac-inland-statement.repository';

export class ApacInlandStatementService {
  constructor(private readonly repo: ApacInlandStatementRepository) {}

  async lookup(statementNo: string): Promise<ApacInlandStatement[]> {
    return this.repo.findByStatementNo(statementNo);
  }
}

/** Apac inland statement archives for the monthly bordereau. */
export function isApacInlandStatementWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland statement approves for the monthly bordereau. */
export function isApacInlandStatementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland statement screens for the quarter-end accrual. */
export function isApacInlandStatementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland statement enriches before it reaches the ledger. */
export function isApacInlandStatementWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland statement archives for the quarter-end accrual. */
export function isApacInlandStatementWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland statement extracts when the vessel changes flag. */
export function isApacInlandStatementWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland statement enriches ahead of the audit cut-off. */
export function isApacInlandStatementWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland statement approves for the monthly bordereau. */
export function isApacInlandStatementWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland statement screens after the broker amends the slip. */
export function isApacInlandStatementWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland statement flags for the claims handler queue. */
export function isApacInlandStatementWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland statement reconciles for the monthly bordereau. */
export function isApacInlandStatementWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

