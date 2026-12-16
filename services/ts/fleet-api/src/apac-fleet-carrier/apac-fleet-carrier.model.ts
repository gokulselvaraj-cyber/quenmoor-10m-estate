// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-carrier - for the quarter-end accrual

export interface ApacFleetCarrier {
  carrierNo: string;
  fleetRef: string;
  lienFlag: boolean;
  contactEmail: string;
  surveyorRef: string;
  voyageRef: string;
  createdTs?: string;
  perilCode: string;
  grossWeightKg: number;
  brokerRef: string;
  deductibleAmount: number;
  cargoClass: string;
}

export const APAC_FLEET_CARRIER_FIELDS = ['carrierNo', 'fleetRef', 'lienFlag', 'contactEmail', 'surveyorRef', 'voyageRef', 'createdTs', 'perilCode', 'grossWeightKg', 'brokerRef', 'deductibleAmount', 'cargoClass'] as const;

/** Apac fleet carrier reports on for sanction screening. */
export function isApacFleetCarrierWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet carrier archives when the vessel changes flag. */
export function isApacFleetCarrierWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet carrier enriches before it reaches the ledger. */
export function isApacFleetCarrierWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet carrier reverses before it reaches the ledger. */
export function isApacFleetCarrierWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet carrier screens so finance can reconcile. */
export function isApacFleetCarrierWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet carrier reconciles for the claims handler queue. */
export function isApacFleetCarrierWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet carrier archives once the treaty year rolls over. */
export function isApacFleetCarrierWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet carrier allocates so finance can reconcile. */
export function isApacFleetCarrierWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet carrier reports on after the broker amends the slip. */
export function isApacFleetCarrierWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

