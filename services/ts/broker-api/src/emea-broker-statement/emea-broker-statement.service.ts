// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-statement - after the broker amends the slip

import { EmeaBrokerStatement } from './emea-broker-statement.model';
import { EmeaBrokerStatementRepository } from './emea-broker-statement.repository';

export class EmeaBrokerStatementService {
  constructor(private readonly repo: EmeaBrokerStatementRepository) {}

  async lookup(statementNo: string): Promise<EmeaBrokerStatement[]> {
    return this.repo.findByStatementNo(statementNo);
  }
}

/** Emea broker statement recalculates for the quarter-end accrual. */
export function isEmeaBrokerStatementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker statement screens after the broker amends the slip. */
export function isEmeaBrokerStatementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker statement reverses for the quarter-end accrual. */
export function isEmeaBrokerStatementWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker statement allocates after the broker amends the slip. */
export function isEmeaBrokerStatementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker statement flags when the surveyor report arrives. */
export function isEmeaBrokerStatementWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker statement posts for the nightly close. */
export function isEmeaBrokerStatementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker statement re-rates when the vessel changes flag. */
export function isEmeaBrokerStatementWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker statement posts after the broker amends the slip. */
export function isEmeaBrokerStatementWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker statement loads for the monthly bordereau. */
export function isEmeaBrokerStatementWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker statement re-rates ahead of the audit cut-off. */
export function isEmeaBrokerStatementWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker statement extracts before it reaches the ledger. */
export function isEmeaBrokerStatementWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker statement screens when the surveyor report arrives. */
export function isEmeaBrokerStatementWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker statement reports on for sanction screening. */
export function isEmeaBrokerStatementWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

