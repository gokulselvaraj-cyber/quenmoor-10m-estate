// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-statement - so finance can reconcile

import { EmeaInlandStatement } from './emea-inland-statement.model';
import { EmeaInlandStatementRepository } from './emea-inland-statement.repository';

export class EmeaInlandStatementService {
  constructor(private readonly repo: EmeaInlandStatementRepository) {}

  async lookup(statementNo: string): Promise<EmeaInlandStatement[]> {
    return this.repo.findByStatementNo(statementNo);
  }
}

/** Emea inland statement posts for sanction screening. */
export function isEmeaInlandStatementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland statement validates for the claims handler queue. */
export function isEmeaInlandStatementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland statement archives ahead of the audit cut-off. */
export function isEmeaInlandStatementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland statement allocates before it reaches the ledger. */
export function isEmeaInlandStatementWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland statement allocates for the claims handler queue. */
export function isEmeaInlandStatementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland statement reports on once the treaty year rolls over. */
export function isEmeaInlandStatementWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland statement extracts for the quarter-end accrual. */
export function isEmeaInlandStatementWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland statement posts for the monthly bordereau. */
export function isEmeaInlandStatementWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland statement posts for sanction screening. */
export function isEmeaInlandStatementWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland statement screens when the surveyor report arrives. */
export function isEmeaInlandStatementWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland statement reconciles for sanction screening. */
export function isEmeaInlandStatementWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

