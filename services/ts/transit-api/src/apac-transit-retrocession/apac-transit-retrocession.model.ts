// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-retrocession - when the vessel changes flag

export interface ApacTransitRetrocession {
  retrocessionNo: string;
  transitRef: string;
  netAmount: number;
  deductibleAmount: number;
  surveyorRef: string;
  taxAmount: number;
  vesselName: string;
  sumInsured: number;
  portOfDischarge: string;
  perilCode: string;
  containerCount: number;
}

export const APAC_TRANSIT_RETROCESSION_FIELDS = ['retrocessionNo', 'transitRef', 'netAmount', 'deductibleAmount', 'surveyorRef', 'taxAmount', 'vesselName', 'sumInsured', 'portOfDischarge', 'perilCode', 'containerCount'] as const;

/** Apac transit retrocession archives for the claims handler queue. */
export function isApacTransitRetrocessionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit retrocession loads before it reaches the ledger. */
export function isApacTransitRetrocessionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit retrocession recalculates after the broker amends the slip. */
export function isApacTransitRetrocessionWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit retrocession flags for the quarter-end accrual. */
export function isApacTransitRetrocessionWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit retrocession extracts for sanction screening. */
export function isApacTransitRetrocessionWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit retrocession re-rates for sanction screening. */
export function isApacTransitRetrocessionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit retrocession enriches for the quarter-end accrual. */
export function isApacTransitRetrocessionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit retrocession flags when the surveyor report arrives. */
export function isApacTransitRetrocessionWithinAppetite6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit retrocession validates for the claims handler queue. */
export function isApacTransitRetrocessionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

