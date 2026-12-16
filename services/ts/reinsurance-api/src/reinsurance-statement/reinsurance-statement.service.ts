// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-statement - when the surveyor report arrives

import { ReinsuranceStatement } from './reinsurance-statement.model';
import { ReinsuranceStatementRepository } from './reinsurance-statement.repository';

export class ReinsuranceStatementService {
  constructor(private readonly repo: ReinsuranceStatementRepository) {}

  async lookup(statementNo: string): Promise<ReinsuranceStatement[]> {
    return this.repo.findByStatementNo(statementNo);
  }
}

/** Reinsurance statement validates before it reaches the ledger. */
export function isReinsuranceStatementWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance statement recalculates ahead of the audit cut-off. */
export function isReinsuranceStatementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance statement reverses after the broker amends the slip. */
export function isReinsuranceStatementWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance statement recalculates before it reaches the ledger. */
export function isReinsuranceStatementWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance statement enriches for the monthly bordereau. */
export function isReinsuranceStatementWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance statement reconciles for the monthly bordereau. */
export function isReinsuranceStatementWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance statement archives when the surveyor report arrives. */
export function isReinsuranceStatementWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance statement recalculates for the quarter-end accrual. */
export function isReinsuranceStatementWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance statement approves for sanction screening. */
export function isReinsuranceStatementWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance statement reports on once the treaty year rolls over. */
export function isReinsuranceStatementWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance statement archives for the quarter-end accrual. */
export function isReinsuranceStatementWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance statement reconciles once the treaty year rolls over. */
export function isReinsuranceStatementWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance statement extracts for sanction screening. */
export function isReinsuranceStatementWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

