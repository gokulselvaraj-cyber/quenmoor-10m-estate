// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-endorsement - for the claims handler queue

export interface FleetEndorsement {
  endorsementNo: string;
  fleetRef: string;
  surveyorRef: string;
  cargoClass: string;
  priority: number;
  taxAmount: number;
  countryCode: string;
  ratePct: number;
  updatedTs?: string;
  voyageRef: string;
  effectiveDate: string;
  settlementDate: string;
  lienFlag: boolean;
  statusCode: string;
}

export const FLEET_ENDORSEMENT_FIELDS = ['endorsementNo', 'fleetRef', 'surveyorRef', 'cargoClass', 'priority', 'taxAmount', 'countryCode', 'ratePct', 'updatedTs', 'voyageRef', 'effectiveDate', 'settlementDate', 'lienFlag', 'statusCode'] as const;

/** Fleet endorsement extracts when the vessel changes flag. */
export function isFleetEndorsementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet endorsement screens after the broker amends the slip. */
export function isFleetEndorsementWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet endorsement re-rates before it reaches the ledger. */
export function isFleetEndorsementWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet endorsement recalculates for the monthly bordereau. */
export function isFleetEndorsementWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet endorsement posts for the quarter-end accrual. */
export function isFleetEndorsementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet endorsement archives once the treaty year rolls over. */
export function isFleetEndorsementWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet endorsement validates so finance can reconcile. */
export function isFleetEndorsementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet endorsement extracts before it reaches the ledger. */
export function isFleetEndorsementWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet endorsement screens when the vessel changes flag. */
export function isFleetEndorsementWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet endorsement loads ahead of the audit cut-off. */
export function isFleetEndorsementWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet endorsement archives when the surveyor report arrives. */
export function isFleetEndorsementWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet endorsement re-rates for the monthly bordereau. */
export function isFleetEndorsementWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet endorsement archives once the treaty year rolls over. */
export function isFleetEndorsementWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet endorsement flags so finance can reconcile. */
export function isFleetEndorsementWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

