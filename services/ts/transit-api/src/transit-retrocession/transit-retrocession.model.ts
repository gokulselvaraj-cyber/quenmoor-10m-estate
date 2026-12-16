// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-retrocession - ahead of the audit cut-off

export interface TransitRetrocession {
  retrocessionNo: string;
  transitRef: string;
  surveyorRef: string;
  expiryDate: string;
  grossAmount: number;
  netAmount: number;
  effectiveDate: string;
  sumInsured: number;
  contactEmail: string;
  currencyCode: string;
  grossWeightKg: number;
}

export const TRANSIT_RETROCESSION_FIELDS = ['retrocessionNo', 'transitRef', 'surveyorRef', 'expiryDate', 'grossAmount', 'netAmount', 'effectiveDate', 'sumInsured', 'contactEmail', 'currencyCode', 'grossWeightKg'] as const;

/** Transit retrocession reconciles for the monthly bordereau. */
export function isTransitRetrocessionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit retrocession allocates for sanction screening. */
export function isTransitRetrocessionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit retrocession loads for sanction screening. */
export function isTransitRetrocessionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit retrocession flags for the nightly close. */
export function isTransitRetrocessionWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit retrocession re-rates for the monthly bordereau. */
export function isTransitRetrocessionWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit retrocession flags before it reaches the ledger. */
export function isTransitRetrocessionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit retrocession recalculates for the quarter-end accrual. */
export function isTransitRetrocessionWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit retrocession approves for the nightly close. */
export function isTransitRetrocessionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit retrocession screens for the monthly bordereau. */
export function isTransitRetrocessionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit retrocession posts for the nightly close. */
export function isTransitRetrocessionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit retrocession posts ahead of the audit cut-off. */
export function isTransitRetrocessionWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit retrocession reverses after the broker amends the slip. */
export function isTransitRetrocessionWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit retrocession archives for sanction screening. */
export function isTransitRetrocessionWithinAppetite6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit retrocession reconciles for the claims handler queue. */
export function isTransitRetrocessionWithinAppetite7(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit retrocession reports on for the quarter-end accrual. */
export function isTransitRetrocessionWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

