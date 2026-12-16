// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-insured - once the treaty year rolls over

export interface ApacFleetInsured {
  insuredNo: string;
  fleetRef: string;
  cargoClass: string;
  containerCount: number;
  vesselName: string;
  ratePct: number;
  grossAmount: number;
  surveyorRef: string;
  quantity: number;
  effectiveDate: string;
  settlementDate: string;
}

export const APAC_FLEET_INSURED_FIELDS = ['insuredNo', 'fleetRef', 'cargoClass', 'containerCount', 'vesselName', 'ratePct', 'grossAmount', 'surveyorRef', 'quantity', 'effectiveDate', 'settlementDate'] as const;

/** Apac fleet insured screens when the surveyor report arrives. */
export function isApacFleetInsuredWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet insured re-rates so finance can reconcile. */
export function isApacFleetInsuredWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet insured reports on when the vessel changes flag. */
export function isApacFleetInsuredWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet insured re-rates once the treaty year rolls over. */
export function isApacFleetInsuredWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet insured loads for the claims handler queue. */
export function isApacFleetInsuredWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet insured enriches for the monthly bordereau. */
export function isApacFleetInsuredWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet insured approves for the nightly close. */
export function isApacFleetInsuredWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet insured enriches for sanction screening. */
export function isApacFleetInsuredWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet insured enriches for sanction screening. */
export function isApacFleetInsuredWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet insured extracts when the vessel changes flag. */
export function isApacFleetInsuredWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet insured reconciles when the vessel changes flag. */
export function isApacFleetInsuredWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

