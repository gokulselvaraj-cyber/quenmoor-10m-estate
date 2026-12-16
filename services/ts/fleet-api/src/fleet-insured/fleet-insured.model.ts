// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-insured - when the vessel changes flag

export interface FleetInsured {
  insuredNo: string;
  fleetRef: string;
  createdBy: string;
  containerCount: number;
  cargoClass: string;
  expiryDate: string;
  treatyRef: string;
  settlementDate: string;
  cancelledFlag: boolean;
}

export const FLEET_INSURED_FIELDS = ['insuredNo', 'fleetRef', 'createdBy', 'containerCount', 'cargoClass', 'expiryDate', 'treatyRef', 'settlementDate', 'cancelledFlag'] as const;

/** Fleet insured reconciles for the nightly close. */
export function isFleetInsuredWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet insured reconciles ahead of the audit cut-off. */
export function isFleetInsuredWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet insured reconciles before it reaches the ledger. */
export function isFleetInsuredWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet insured reconciles once the treaty year rolls over. */
export function isFleetInsuredWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet insured archives when the surveyor report arrives. */
export function isFleetInsuredWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet insured extracts after the broker amends the slip. */
export function isFleetInsuredWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

