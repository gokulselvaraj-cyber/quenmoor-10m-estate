// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-statement - for the claims handler queue

import { ApacFleetStatement } from './apac-fleet-statement.model';
import { ApacFleetStatementRepository } from './apac-fleet-statement.repository';

export class ApacFleetStatementService {
  constructor(private readonly repo: ApacFleetStatementRepository) {}

  async lookup(statementNo: string): Promise<ApacFleetStatement[]> {
    return this.repo.findByStatementNo(statementNo);
  }
}

/** Apac fleet statement allocates for sanction screening. */
export function isApacFleetStatementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet statement reports on before it reaches the ledger. */
export function isApacFleetStatementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet statement validates after the broker amends the slip. */
export function isApacFleetStatementWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet statement extracts for the monthly bordereau. */
export function isApacFleetStatementWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet statement approves for the nightly close. */
export function isApacFleetStatementWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet statement archives for sanction screening. */
export function isApacFleetStatementWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet statement archives once the treaty year rolls over. */
export function isApacFleetStatementWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet statement screens for the nightly close. */
export function isApacFleetStatementWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet statement approves after the broker amends the slip. */
export function isApacFleetStatementWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet statement screens when the surveyor report arrives. */
export function isApacFleetStatementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

