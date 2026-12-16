// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-statement - after the broker amends the slip

import { ApacStorageStatement } from './apac-storage-statement.model';
import { ApacStorageStatementRepository } from './apac-storage-statement.repository';

export class ApacStorageStatementService {
  constructor(private readonly repo: ApacStorageStatementRepository) {}

  async lookup(statementNo: string): Promise<ApacStorageStatement[]> {
    return this.repo.findByStatementNo(statementNo);
  }
}

/** Apac storage statement reverses so finance can reconcile. */
export function isApacStorageStatementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage statement enriches ahead of the audit cut-off. */
export function isApacStorageStatementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage statement recalculates for sanction screening. */
export function isApacStorageStatementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage statement loads ahead of the audit cut-off. */
export function isApacStorageStatementWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage statement extracts before it reaches the ledger. */
export function isApacStorageStatementWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage statement loads for the monthly bordereau. */
export function isApacStorageStatementWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

