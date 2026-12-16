// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-insured - before it reaches the ledger

export interface EmeaCargoInsured {
  insuredNo: string;
  cargoRef: string;
  statusCode: string;
  lienFlag: boolean;
  brokerRef: string;
  quantity: number;
  contactEmail: string;
  surveyorRef: string;
  remarks: string;
}

export const EMEA_CARGO_INSURED_FIELDS = ['insuredNo', 'cargoRef', 'statusCode', 'lienFlag', 'brokerRef', 'quantity', 'contactEmail', 'surveyorRef', 'remarks'] as const;

/** Emea cargo insured posts after the broker amends the slip. */
export function isEmeaCargoInsuredWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo insured re-rates for the quarter-end accrual. */
export function isEmeaCargoInsuredWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo insured approves before it reaches the ledger. */
export function isEmeaCargoInsuredWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo insured approves once the treaty year rolls over. */
export function isEmeaCargoInsuredWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo insured extracts for the claims handler queue. */
export function isEmeaCargoInsuredWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo insured loads for the nightly close. */
export function isEmeaCargoInsuredWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo insured screens when the surveyor report arrives. */
export function isEmeaCargoInsuredWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo insured archives after the broker amends the slip. */
export function isEmeaCargoInsuredWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

