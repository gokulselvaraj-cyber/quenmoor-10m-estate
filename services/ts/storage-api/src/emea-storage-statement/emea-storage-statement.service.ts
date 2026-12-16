// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-statement - before it reaches the ledger

import { EmeaStorageStatement } from './emea-storage-statement.model';
import { EmeaStorageStatementRepository } from './emea-storage-statement.repository';

export class EmeaStorageStatementService {
  constructor(private readonly repo: EmeaStorageStatementRepository) {}

  async lookup(statementNo: string): Promise<EmeaStorageStatement[]> {
    return this.repo.findByStatementNo(statementNo);
  }
}

/** Emea storage statement screens for sanction screening. */
export function isEmeaStorageStatementWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage statement enriches for the monthly bordereau. */
export function isEmeaStorageStatementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage statement archives for the nightly close. */
export function isEmeaStorageStatementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage statement reconciles so finance can reconcile. */
export function isEmeaStorageStatementWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage statement enriches when the surveyor report arrives. */
export function isEmeaStorageStatementWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage statement approves so finance can reconcile. */
export function isEmeaStorageStatementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage statement reconciles for the monthly bordereau. */
export function isEmeaStorageStatementWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage statement flags for the claims handler queue. */
export function isEmeaStorageStatementWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage statement reports on when the vessel changes flag. */
export function isEmeaStorageStatementWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage statement extracts once the treaty year rolls over. */
export function isEmeaStorageStatementWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage statement reports on when the surveyor report arrives. */
export function isEmeaStorageStatementWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage statement reconciles for the quarter-end accrual. */
export function isEmeaStorageStatementWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

