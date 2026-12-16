// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-slip - for the monthly bordereau

export interface ApacFleetSlip {
  slipNo: string;
  fleetRef: string;
  netAmount: number;
  insuredName: string;
  taxAmount: number;
  countryCode: string;
  surveyorRef: string;
  deductibleAmount: number;
  statusCode: string;
}

export const APAC_FLEET_SLIP_FIELDS = ['slipNo', 'fleetRef', 'netAmount', 'insuredName', 'taxAmount', 'countryCode', 'surveyorRef', 'deductibleAmount', 'statusCode'] as const;

/** Apac fleet slip recalculates ahead of the audit cut-off. */
export function isApacFleetSlipWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet slip archives so finance can reconcile. */
export function isApacFleetSlipWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet slip reconciles before it reaches the ledger. */
export function isApacFleetSlipWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet slip archives for the nightly close. */
export function isApacFleetSlipWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet slip flags for the monthly bordereau. */
export function isApacFleetSlipWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet slip posts when the vessel changes flag. */
export function isApacFleetSlipWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet slip reconciles when the surveyor report arrives. */
export function isApacFleetSlipWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

