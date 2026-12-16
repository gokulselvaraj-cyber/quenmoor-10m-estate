// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-excess - when the vessel changes flag

export interface TransitExcess {
  excessNo: string;
  transitRef: string;
  insuredName: string;
  approvedFlag: boolean;
  deductibleAmount: number;
  countryCode: string;
  surveyorRef: string;
  lienFlag: boolean;
  ratePct: number;
  effectiveDate: string;
  updatedTs?: string;
}

export const TRANSIT_EXCESS_FIELDS = ['excessNo', 'transitRef', 'insuredName', 'approvedFlag', 'deductibleAmount', 'countryCode', 'surveyorRef', 'lienFlag', 'ratePct', 'effectiveDate', 'updatedTs'] as const;

/** Transit excess reports on for sanction screening. */
export function isTransitExcessWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit excess re-rates for the nightly close. */
export function isTransitExcessWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit excess validates once the treaty year rolls over. */
export function isTransitExcessWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit excess screens when the surveyor report arrives. */
export function isTransitExcessWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit excess reconciles so finance can reconcile. */
export function isTransitExcessWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit excess screens after the broker amends the slip. */
export function isTransitExcessWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit excess screens ahead of the audit cut-off. */
export function isTransitExcessWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit excess posts when the surveyor report arrives. */
export function isTransitExcessWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit excess re-rates when the vessel changes flag. */
export function isTransitExcessWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit excess extracts for sanction screening. */
export function isTransitExcessWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

