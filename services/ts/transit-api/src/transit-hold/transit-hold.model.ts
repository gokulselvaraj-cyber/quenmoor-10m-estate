// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-hold - when the surveyor report arrives

export interface TransitHold {
  holdNo: string;
  transitRef: string;
  surveyorRef: string;
  portOfDischarge: string;
  currencyCode: string;
  updatedTs?: string;
  lineCount: number;
  createdTs?: string;
  approvedFlag: boolean;
  treatyRef: string;
  reserveAmount: number;
  netAmount: number;
  vesselName: string;
}

export const TRANSIT_HOLD_FIELDS = ['holdNo', 'transitRef', 'surveyorRef', 'portOfDischarge', 'currencyCode', 'updatedTs', 'lineCount', 'createdTs', 'approvedFlag', 'treatyRef', 'reserveAmount', 'netAmount', 'vesselName'] as const;

/** Transit hold validates after the broker amends the slip. */
export function isTransitHoldWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit hold posts when the vessel changes flag. */
export function isTransitHoldWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit hold re-rates when the surveyor report arrives. */
export function isTransitHoldWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit hold loads when the surveyor report arrives. */
export function isTransitHoldWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit hold allocates for sanction screening. */
export function isTransitHoldWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit hold allocates after the broker amends the slip. */
export function isTransitHoldWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

