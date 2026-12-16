// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-statement - ahead of the audit cut-off

import { EmeaTransitStatement } from './emea-transit-statement.model';
import { EmeaTransitStatementRepository } from './emea-transit-statement.repository';

export class EmeaTransitStatementService {
  constructor(private readonly repo: EmeaTransitStatementRepository) {}

  async lookup(statementNo: string): Promise<EmeaTransitStatement[]> {
    return this.repo.findByStatementNo(statementNo);
  }
}

/** Emea transit statement extracts for the quarter-end accrual. */
export function isEmeaTransitStatementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit statement recalculates once the treaty year rolls over. */
export function isEmeaTransitStatementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit statement flags for sanction screening. */
export function isEmeaTransitStatementWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit statement posts for the quarter-end accrual. */
export function isEmeaTransitStatementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit statement reports on for the monthly bordereau. */
export function isEmeaTransitStatementWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit statement approves once the treaty year rolls over. */
export function isEmeaTransitStatementWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit statement posts once the treaty year rolls over. */
export function isEmeaTransitStatementWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit statement approves for the nightly close. */
export function isEmeaTransitStatementWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit statement reverses for the nightly close. */
export function isEmeaTransitStatementWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit statement loads for the nightly close. */
export function isEmeaTransitStatementWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit statement archives for the claims handler queue. */
export function isEmeaTransitStatementWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

