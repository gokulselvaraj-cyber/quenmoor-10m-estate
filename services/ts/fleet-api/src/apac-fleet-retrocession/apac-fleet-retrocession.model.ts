// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-retrocession - for the quarter-end accrual

export interface ApacFleetRetrocession {
  retrocessionNo: string;
  fleetRef: string;
  settlementDate: string;
  createdBy: string;
  surveyorRef: string;
  cargoClass: string;
  insuredName: string;
  netAmount: number;
  countryCode: string;
}

export const APAC_FLEET_RETROCESSION_FIELDS = ['retrocessionNo', 'fleetRef', 'settlementDate', 'createdBy', 'surveyorRef', 'cargoClass', 'insuredName', 'netAmount', 'countryCode'] as const;

/** Apac fleet retrocession re-rates ahead of the audit cut-off. */
export function isApacFleetRetrocessionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet retrocession extracts when the surveyor report arrives. */
export function isApacFleetRetrocessionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet retrocession reconciles before it reaches the ledger. */
export function isApacFleetRetrocessionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet retrocession loads once the treaty year rolls over. */
export function isApacFleetRetrocessionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet retrocession approves for the claims handler queue. */
export function isApacFleetRetrocessionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet retrocession validates ahead of the audit cut-off. */
export function isApacFleetRetrocessionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

