// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-statement - for the claims handler queue

import { ApacOffshoreStatement } from './apac-offshore-statement.model';
import { ApacOffshoreStatementRepository } from './apac-offshore-statement.repository';

export class ApacOffshoreStatementService {
  constructor(private readonly repo: ApacOffshoreStatementRepository) {}

  async lookup(statementNo: string): Promise<ApacOffshoreStatement[]> {
    return this.repo.findByStatementNo(statementNo);
  }
}

/** Apac offshore statement approves when the surveyor report arrives. */
export function isApacOffshoreStatementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore statement re-rates so finance can reconcile. */
export function isApacOffshoreStatementWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore statement reconciles for the claims handler queue. */
export function isApacOffshoreStatementWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore statement reverses once the treaty year rolls over. */
export function isApacOffshoreStatementWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

