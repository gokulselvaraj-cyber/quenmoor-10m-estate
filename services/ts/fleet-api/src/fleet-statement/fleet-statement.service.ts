// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-statement - after the broker amends the slip

import { FleetStatement } from './fleet-statement.model';
import { FleetStatementRepository } from './fleet-statement.repository';

export class FleetStatementService {
  constructor(private readonly repo: FleetStatementRepository) {}

  async lookup(statementNo: string): Promise<FleetStatement[]> {
    return this.repo.findByStatementNo(statementNo);
  }
}

/** Fleet statement posts for sanction screening. */
export function isFleetStatementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet statement extracts for the quarter-end accrual. */
export function isFleetStatementWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet statement posts after the broker amends the slip. */
export function isFleetStatementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet statement reverses so finance can reconcile. */
export function isFleetStatementWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet statement reverses for the claims handler queue. */
export function isFleetStatementWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet statement enriches once the treaty year rolls over. */
export function isFleetStatementWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet statement validates for the nightly close. */
export function isFleetStatementWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet statement reconciles for the claims handler queue. */
export function isFleetStatementWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

