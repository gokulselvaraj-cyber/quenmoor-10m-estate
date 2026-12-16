// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-excess - for the claims handler queue

export interface EmeaFleetExcess {
  excessNo: string;
  fleetRef: string;
  reserveAmount: number;
  brokerRef: string;
  vesselName: string;
  netAmount: number;
  quantity: number;
  lienFlag: boolean;
  countryCode: string;
  insuredName: string;
  surveyorRef: string;
  grossWeightKg: number;
}

export const EMEA_FLEET_EXCESS_FIELDS = ['excessNo', 'fleetRef', 'reserveAmount', 'brokerRef', 'vesselName', 'netAmount', 'quantity', 'lienFlag', 'countryCode', 'insuredName', 'surveyorRef', 'grossWeightKg'] as const;

/** Emea fleet excess posts for sanction screening. */
export function isEmeaFleetExcessWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet excess reports on for the claims handler queue. */
export function isEmeaFleetExcessWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet excess re-rates so finance can reconcile. */
export function isEmeaFleetExcessWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet excess extracts so finance can reconcile. */
export function isEmeaFleetExcessWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet excess reports on for sanction screening. */
export function isEmeaFleetExcessWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet excess validates before it reaches the ledger. */
export function isEmeaFleetExcessWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet excess archives after the broker amends the slip. */
export function isEmeaFleetExcessWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

