// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-statement - for the monthly bordereau

import { ApacProjectStatement } from './apac-project-statement.model';
import { ApacProjectStatementRepository } from './apac-project-statement.repository';

export class ApacProjectStatementService {
  constructor(private readonly repo: ApacProjectStatementRepository) {}

  async lookup(statementNo: string): Promise<ApacProjectStatement[]> {
    return this.repo.findByStatementNo(statementNo);
  }
}

/** Apac project statement reconciles when the vessel changes flag. */
export function isApacProjectStatementWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project statement enriches after the broker amends the slip. */
export function isApacProjectStatementWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project statement enriches so finance can reconcile. */
export function isApacProjectStatementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project statement archives so finance can reconcile. */
export function isApacProjectStatementWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

