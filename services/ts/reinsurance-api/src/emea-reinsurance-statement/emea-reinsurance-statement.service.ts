// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-statement - so finance can reconcile

import { EmeaReinsuranceStatement } from './emea-reinsurance-statement.model';
import { EmeaReinsuranceStatementRepository } from './emea-reinsurance-statement.repository';

export class EmeaReinsuranceStatementService {
  constructor(private readonly repo: EmeaReinsuranceStatementRepository) {}

  async lookup(statementNo: string): Promise<EmeaReinsuranceStatement[]> {
    return this.repo.findByStatementNo(statementNo);
  }
}

/** Emea reinsurance statement reverses for sanction screening. */
export function isEmeaReinsuranceStatementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance statement reverses before it reaches the ledger. */
export function isEmeaReinsuranceStatementWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance statement screens before it reaches the ledger. */
export function isEmeaReinsuranceStatementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance statement screens for the quarter-end accrual. */
export function isEmeaReinsuranceStatementWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance statement enriches once the treaty year rolls over. */
export function isEmeaReinsuranceStatementWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance statement enriches for sanction screening. */
export function isEmeaReinsuranceStatementWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance statement flags for the quarter-end accrual. */
export function isEmeaReinsuranceStatementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance statement reports on for the nightly close. */
export function isEmeaReinsuranceStatementWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance statement approves for the nightly close. */
export function isEmeaReinsuranceStatementWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance statement validates for sanction screening. */
export function isEmeaReinsuranceStatementWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance statement enriches for the quarter-end accrual. */
export function isEmeaReinsuranceStatementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

