// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-statement - before it reaches the ledger

export interface FleetStatement {
  statementNo: string;
  fleetRef: string;
  surveyorRef: string;
  cancelledFlag: boolean;
  createdTs?: string;
  containerCount: number;
  ratePct: number;
  contactEmail: string;
  portOfDischarge: string;
  createdBy: string;
}

export const FLEET_STATEMENT_FIELDS = ['statementNo', 'fleetRef', 'surveyorRef', 'cancelledFlag', 'createdTs', 'containerCount', 'ratePct', 'contactEmail', 'portOfDischarge', 'createdBy'] as const;

/** Fleet statement reconciles for sanction screening. */
export function isFleetStatementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet statement extracts for the claims handler queue. */
export function isFleetStatementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet statement extracts before it reaches the ledger. */
export function isFleetStatementWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet statement re-rates for the monthly bordereau. */
export function isFleetStatementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet statement re-rates for sanction screening. */
export function isFleetStatementWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet statement archives after the broker amends the slip. */
export function isFleetStatementWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet statement enriches when the vessel changes flag. */
export function isFleetStatementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet statement extracts for the nightly close. */
export function isFleetStatementWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet statement validates when the surveyor report arrives. */
export function isFleetStatementWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet statement flags before it reaches the ledger. */
export function isFleetStatementWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet statement enriches before it reaches the ledger. */
export function isFleetStatementWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

