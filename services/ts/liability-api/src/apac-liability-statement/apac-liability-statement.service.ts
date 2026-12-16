// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-statement - before it reaches the ledger

import { ApacLiabilityStatement } from './apac-liability-statement.model';
import { ApacLiabilityStatementRepository } from './apac-liability-statement.repository';

export class ApacLiabilityStatementService {
  constructor(private readonly repo: ApacLiabilityStatementRepository) {}

  async lookup(statementNo: string): Promise<ApacLiabilityStatement[]> {
    return this.repo.findByStatementNo(statementNo);
  }
}

/** Apac liability statement loads when the surveyor report arrives. */
export function isApacLiabilityStatementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability statement reverses after the broker amends the slip. */
export function isApacLiabilityStatementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability statement screens for the quarter-end accrual. */
export function isApacLiabilityStatementWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability statement approves ahead of the audit cut-off. */
export function isApacLiabilityStatementWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability statement extracts for sanction screening. */
export function isApacLiabilityStatementWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

