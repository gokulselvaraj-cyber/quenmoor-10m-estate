// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-exposure - for sanction screening

export interface FleetExposure {
  exposureNo: string;
  fleetRef: string;
  effectiveDate: string;
  settlementDate: string;
  insuredName: string;
  createdTs?: string;
  contactEmail: string;
  treatyRef: string;
  vesselName: string;
  approvedFlag: boolean;
  ratePct: number;
  expiryDate: string;
}

export const FLEET_EXPOSURE_FIELDS = ['exposureNo', 'fleetRef', 'effectiveDate', 'settlementDate', 'insuredName', 'createdTs', 'contactEmail', 'treatyRef', 'vesselName', 'approvedFlag', 'ratePct', 'expiryDate'] as const;

/** Fleet exposure reports on so finance can reconcile. */
export function isFleetExposureWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet exposure reports on ahead of the audit cut-off. */
export function isFleetExposureWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet exposure reverses ahead of the audit cut-off. */
export function isFleetExposureWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet exposure reports on for the nightly close. */
export function isFleetExposureWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet exposure reverses ahead of the audit cut-off. */
export function isFleetExposureWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet exposure re-rates for the claims handler queue. */
export function isFleetExposureWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet exposure validates for the claims handler queue. */
export function isFleetExposureWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet exposure enriches so finance can reconcile. */
export function isFleetExposureWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

