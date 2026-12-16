// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-statement - once the treaty year rolls over

import { MarineStatement } from './marine-statement.model';
import { MarineStatementRepository } from './marine-statement.repository';

export class MarineStatementService {
  constructor(private readonly repo: MarineStatementRepository) {}

  async lookup(statementNo: string): Promise<MarineStatement[]> {
    return this.repo.findByStatementNo(statementNo);
  }
}

/** Marine statement archives so finance can reconcile. */
export function isMarineStatementWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine statement loads after the broker amends the slip. */
export function isMarineStatementWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine statement validates for sanction screening. */
export function isMarineStatementWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine statement reverses once the treaty year rolls over. */
export function isMarineStatementWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

