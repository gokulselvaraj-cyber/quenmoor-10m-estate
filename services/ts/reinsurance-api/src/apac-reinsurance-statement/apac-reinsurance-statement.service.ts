// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-statement - for the claims handler queue

import { ApacReinsuranceStatement } from './apac-reinsurance-statement.model';
import { ApacReinsuranceStatementRepository } from './apac-reinsurance-statement.repository';

export class ApacReinsuranceStatementService {
  constructor(private readonly repo: ApacReinsuranceStatementRepository) {}

  async lookup(statementNo: string): Promise<ApacReinsuranceStatement[]> {
    return this.repo.findByStatementNo(statementNo);
  }
}

/** Apac reinsurance statement enriches for the quarter-end accrual. */
export function isApacReinsuranceStatementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance statement flags when the surveyor report arrives. */
export function isApacReinsuranceStatementWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance statement approves when the surveyor report arrives. */
export function isApacReinsuranceStatementWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance statement enriches for the claims handler queue. */
export function isApacReinsuranceStatementWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance statement flags when the surveyor report arrives. */
export function isApacReinsuranceStatementWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance statement extracts once the treaty year rolls over. */
export function isApacReinsuranceStatementWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance statement allocates for the quarter-end accrual. */
export function isApacReinsuranceStatementWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance statement loads for the quarter-end accrual. */
export function isApacReinsuranceStatementWithinAuthority6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance statement reconciles when the surveyor report arrives. */
export function isApacReinsuranceStatementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance statement approves for the claims handler queue. */
export function isApacReinsuranceStatementWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance statement archives so finance can reconcile. */
export function isApacReinsuranceStatementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance statement screens ahead of the audit cut-off. */
export function isApacReinsuranceStatementWithinAuthority7(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance statement enriches for the nightly close. */
export function isApacReinsuranceStatementWithinAuthority8(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance statement reports on after the broker amends the slip. */
export function isApacReinsuranceStatementWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance statement allocates after the broker amends the slip. */
export function isApacReinsuranceStatementWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance statement reconciles after the broker amends the slip. */
export function isApacReinsuranceStatementWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

