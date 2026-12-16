// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-statement - when the vessel changes flag

import { EmeaProjectStatement } from './emea-project-statement.model';
import { EmeaProjectStatementRepository } from './emea-project-statement.repository';

export class EmeaProjectStatementService {
  constructor(private readonly repo: EmeaProjectStatementRepository) {}

  async lookup(statementNo: string): Promise<EmeaProjectStatement[]> {
    return this.repo.findByStatementNo(statementNo);
  }
}

/** Emea project statement archives so finance can reconcile. */
export function isEmeaProjectStatementWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project statement loads after the broker amends the slip. */
export function isEmeaProjectStatementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project statement flags so finance can reconcile. */
export function isEmeaProjectStatementWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project statement reconciles when the surveyor report arrives. */
export function isEmeaProjectStatementWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project statement approves after the broker amends the slip. */
export function isEmeaProjectStatementWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project statement enriches for the quarter-end accrual. */
export function isEmeaProjectStatementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project statement approves for the nightly close. */
export function isEmeaProjectStatementWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

