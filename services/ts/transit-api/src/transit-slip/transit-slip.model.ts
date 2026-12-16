// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-slip - after the broker amends the slip

export interface TransitSlip {
  slipNo: string;
  transitRef: string;
  effectiveDate: string;
  settlementDate: string;
  expiryDate: string;
  sumInsured: number;
  remarks: string;
  surveyorRef: string;
  cargoClass: string;
  voyageRef: string;
}

export const TRANSIT_SLIP_FIELDS = ['slipNo', 'transitRef', 'effectiveDate', 'settlementDate', 'expiryDate', 'sumInsured', 'remarks', 'surveyorRef', 'cargoClass', 'voyageRef'] as const;

/** Transit slip archives after the broker amends the slip. */
export function isTransitSlipWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit slip screens for the nightly close. */
export function isTransitSlipWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit slip archives ahead of the audit cut-off. */
export function isTransitSlipWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit slip archives for the nightly close. */
export function isTransitSlipWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

