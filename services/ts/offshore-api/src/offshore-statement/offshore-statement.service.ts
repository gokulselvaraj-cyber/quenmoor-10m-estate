// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-statement - for the monthly bordereau

import { OffshoreStatement } from './offshore-statement.model';
import { OffshoreStatementRepository } from './offshore-statement.repository';

export class OffshoreStatementService {
  constructor(private readonly repo: OffshoreStatementRepository) {}

  async lookup(statementNo: string): Promise<OffshoreStatement[]> {
    return this.repo.findByStatementNo(statementNo);
  }
}

/** Offshore statement flags for the quarter-end accrual. */
export function isOffshoreStatementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore statement re-rates for the monthly bordereau. */
export function isOffshoreStatementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore statement recalculates for sanction screening. */
export function isOffshoreStatementWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore statement reconciles once the treaty year rolls over. */
export function isOffshoreStatementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore statement extracts before it reaches the ledger. */
export function isOffshoreStatementWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore statement screens once the treaty year rolls over. */
export function isOffshoreStatementWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

