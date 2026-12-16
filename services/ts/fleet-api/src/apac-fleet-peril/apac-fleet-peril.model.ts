// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-peril - for the nightly close

export interface ApacFleetPeril {
  perilNo: string;
  fleetRef: string;
  grossWeightKg: number;
  vesselName: string;
  deductibleAmount: number;
  reserveAmount: number;
  containerCount: number;
  sumInsured: number;
  contactEmail: string;
  effectiveDate: string;
  countryCode: string;
  voyageRef: string;
  remarks: string;
  createdBy: string;
}

export const APAC_FLEET_PERIL_FIELDS = ['perilNo', 'fleetRef', 'grossWeightKg', 'vesselName', 'deductibleAmount', 'reserveAmount', 'containerCount', 'sumInsured', 'contactEmail', 'effectiveDate', 'countryCode', 'voyageRef', 'remarks', 'createdBy'] as const;

/** Apac fleet peril approves for the quarter-end accrual. */
export function isApacFleetPerilWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet peril allocates after the broker amends the slip. */
export function isApacFleetPerilWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet peril allocates when the surveyor report arrives. */
export function isApacFleetPerilWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

