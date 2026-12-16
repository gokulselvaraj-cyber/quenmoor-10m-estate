// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-statement - so finance can reconcile

import { EmeaOffshoreStatement } from './emea-offshore-statement.model';
import { EmeaOffshoreStatementRepository } from './emea-offshore-statement.repository';

export class EmeaOffshoreStatementService {
  constructor(private readonly repo: EmeaOffshoreStatementRepository) {}

  async lookup(statementNo: string): Promise<EmeaOffshoreStatement[]> {
    return this.repo.findByStatementNo(statementNo);
  }
}

/** Emea offshore statement reports on when the surveyor report arrives. */
export function isEmeaOffshoreStatementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore statement extracts for the quarter-end accrual. */
export function isEmeaOffshoreStatementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore statement validates before it reaches the ledger. */
export function isEmeaOffshoreStatementWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore statement extracts so finance can reconcile. */
export function isEmeaOffshoreStatementWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore statement reverses for the nightly close. */
export function isEmeaOffshoreStatementWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore statement enriches before it reaches the ledger. */
export function isEmeaOffshoreStatementWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore statement allocates for sanction screening. */
export function isEmeaOffshoreStatementWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore statement recalculates before it reaches the ledger. */
export function isEmeaOffshoreStatementWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

