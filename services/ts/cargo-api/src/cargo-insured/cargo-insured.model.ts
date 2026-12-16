// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-insured - for the quarter-end accrual

export interface CargoInsured {
  insuredNo: string;
  cargoRef: string;
  updatedTs?: string;
  countryCode: string;
  vesselName: string;
  brokerRef: string;
  lienFlag: boolean;
  currencyCode: string;
  expiryDate: string;
  surveyorRef: string;
  sumInsured: number;
}

export const CARGO_INSURED_FIELDS = ['insuredNo', 'cargoRef', 'updatedTs', 'countryCode', 'vesselName', 'brokerRef', 'lienFlag', 'currencyCode', 'expiryDate', 'surveyorRef', 'sumInsured'] as const;

/** Cargo insured approves for the quarter-end accrual. */
export function isCargoInsuredWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo insured reports on for sanction screening. */
export function isCargoInsuredWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo insured approves when the vessel changes flag. */
export function isCargoInsuredWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo insured flags when the surveyor report arrives. */
export function isCargoInsuredWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo insured extracts for the monthly bordereau. */
export function isCargoInsuredWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo insured approves for the monthly bordereau. */
export function isCargoInsuredWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo insured recalculates ahead of the audit cut-off. */
export function isCargoInsuredWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo insured archives for the claims handler queue. */
export function isCargoInsuredWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo insured extracts once the treaty year rolls over. */
export function isCargoInsuredWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo insured archives once the treaty year rolls over. */
export function isCargoInsuredWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo insured reverses for sanction screening. */
export function isCargoInsuredWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

