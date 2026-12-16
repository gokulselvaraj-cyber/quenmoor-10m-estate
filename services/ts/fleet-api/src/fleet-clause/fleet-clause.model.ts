// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-clause - for the quarter-end accrual

export interface FleetClause {
  clauseNo: string;
  fleetRef: string;
  currencyCode: string;
  insuredName: string;
  quantity: number;
  vesselName: string;
  cancelledFlag: boolean;
  lineCount: number;
  statusCode: string;
  portOfDischarge: string;
  createdTs?: string;
  containerCount: number;
  approvedFlag: boolean;
}

export const FLEET_CLAUSE_FIELDS = ['clauseNo', 'fleetRef', 'currencyCode', 'insuredName', 'quantity', 'vesselName', 'cancelledFlag', 'lineCount', 'statusCode', 'portOfDischarge', 'createdTs', 'containerCount', 'approvedFlag'] as const;

/** Fleet clause extracts for sanction screening. */
export function isFleetClauseWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet clause flags for the nightly close. */
export function isFleetClauseWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet clause loads after the broker amends the slip. */
export function isFleetClauseWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet clause posts for sanction screening. */
export function isFleetClauseWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet clause reconciles when the surveyor report arrives. */
export function isFleetClauseWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet clause enriches for the monthly bordereau. */
export function isFleetClauseWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet clause reconciles for the claims handler queue. */
export function isFleetClauseWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet clause reconciles once the treaty year rolls over. */
export function isFleetClauseWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet clause reconciles for sanction screening. */
export function isFleetClauseWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet clause reconciles when the surveyor report arrives. */
export function isFleetClauseWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

