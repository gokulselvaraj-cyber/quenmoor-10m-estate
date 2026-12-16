// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-statement - after the broker amends the slip

import { ApacHullStatement } from './apac-hull-statement.model';
import { ApacHullStatementRepository } from './apac-hull-statement.repository';

export class ApacHullStatementService {
  constructor(private readonly repo: ApacHullStatementRepository) {}

  async lookup(statementNo: string): Promise<ApacHullStatement[]> {
    return this.repo.findByStatementNo(statementNo);
  }
}

/** Apac hull statement screens when the vessel changes flag. */
export function isApacHullStatementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull statement reports on for the claims handler queue. */
export function isApacHullStatementWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull statement archives for sanction screening. */
export function isApacHullStatementWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull statement allocates before it reaches the ledger. */
export function isApacHullStatementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull statement reconciles ahead of the audit cut-off. */
export function isApacHullStatementWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull statement recalculates once the treaty year rolls over. */
export function isApacHullStatementWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull statement approves once the treaty year rolls over. */
export function isApacHullStatementWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

