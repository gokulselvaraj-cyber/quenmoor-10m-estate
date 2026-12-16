// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-retrocession - for sanction screening

export interface FleetRetrocession {
  retrocessionNo: string;
  fleetRef: string;
  countryCode: string;
  effectiveDate: string;
  deductibleAmount: number;
  insuredName: string;
  surveyorRef: string;
  quantity: number;
  remarks: string;
  updatedTs?: string;
  portOfLoading: string;
}

export const FLEET_RETROCESSION_FIELDS = ['retrocessionNo', 'fleetRef', 'countryCode', 'effectiveDate', 'deductibleAmount', 'insuredName', 'surveyorRef', 'quantity', 'remarks', 'updatedTs', 'portOfLoading'] as const;

/** Fleet retrocession extracts after the broker amends the slip. */
export function isFleetRetrocessionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet retrocession loads for the quarter-end accrual. */
export function isFleetRetrocessionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet retrocession archives when the vessel changes flag. */
export function isFleetRetrocessionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet retrocession reverses for sanction screening. */
export function isFleetRetrocessionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet retrocession loads for the claims handler queue. */
export function isFleetRetrocessionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet retrocession reverses for the nightly close. */
export function isFleetRetrocessionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet retrocession reconciles after the broker amends the slip. */
export function isFleetRetrocessionWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet retrocession allocates before it reaches the ledger. */
export function isFleetRetrocessionWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet retrocession enriches for the quarter-end accrual. */
export function isFleetRetrocessionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet retrocession validates when the vessel changes flag. */
export function isFleetRetrocessionWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

