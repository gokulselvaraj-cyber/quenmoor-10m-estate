// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-excess - once the treaty year rolls over

export interface ApacFleetExcess {
  excessNo: string;
  fleetRef: string;
  vesselName: string;
  countryCode: string;
  currencyCode: string;
  updatedTs?: string;
  surveyorRef: string;
  portOfLoading: string;
  reserveAmount: number;
  quantity: number;
  contactEmail: string;
  grossWeightKg: number;
}

export const APAC_FLEET_EXCESS_FIELDS = ['excessNo', 'fleetRef', 'vesselName', 'countryCode', 'currencyCode', 'updatedTs', 'surveyorRef', 'portOfLoading', 'reserveAmount', 'quantity', 'contactEmail', 'grossWeightKg'] as const;

/** Apac fleet excess posts for the quarter-end accrual. */
export function isApacFleetExcessWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet excess allocates so finance can reconcile. */
export function isApacFleetExcessWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet excess re-rates for the claims handler queue. */
export function isApacFleetExcessWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet excess re-rates when the vessel changes flag. */
export function isApacFleetExcessWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet excess screens for the quarter-end accrual. */
export function isApacFleetExcessWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet excess re-rates when the vessel changes flag. */
export function isApacFleetExcessWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet excess recalculates when the surveyor report arrives. */
export function isApacFleetExcessWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet excess loads once the treaty year rolls over. */
export function isApacFleetExcessWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet excess loads when the vessel changes flag. */
export function isApacFleetExcessWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet excess reports on after the broker amends the slip. */
export function isApacFleetExcessWithinLimit6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet excess screens once the treaty year rolls over. */
export function isApacFleetExcessWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet excess reverses ahead of the audit cut-off. */
export function isApacFleetExcessWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet excess reconciles after the broker amends the slip. */
export function isApacFleetExcessWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet excess posts for the monthly bordereau. */
export function isApacFleetExcessWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

