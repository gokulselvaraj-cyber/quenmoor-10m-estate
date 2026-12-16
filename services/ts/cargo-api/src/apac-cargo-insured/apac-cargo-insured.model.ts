// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-insured - for the nightly close

export interface ApacCargoInsured {
  insuredNo: string;
  cargoRef: string;
  insuredName: string;
  voyageRef: string;
  portOfDischarge: string;
  surveyorRef: string;
  netAmount: number;
  taxAmount: number;
  perilCode: string;
  approvedFlag: boolean;
  treatyRef: string;
  expiryDate: string;
  cancelledFlag: boolean;
  statusCode: string;
}

export const APAC_CARGO_INSURED_FIELDS = ['insuredNo', 'cargoRef', 'insuredName', 'voyageRef', 'portOfDischarge', 'surveyorRef', 'netAmount', 'taxAmount', 'perilCode', 'approvedFlag', 'treatyRef', 'expiryDate', 'cancelledFlag', 'statusCode'] as const;

/** Apac cargo insured re-rates for sanction screening. */
export function isApacCargoInsuredWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo insured extracts after the broker amends the slip. */
export function isApacCargoInsuredWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo insured recalculates for the claims handler queue. */
export function isApacCargoInsuredWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo insured extracts for the monthly bordereau. */
export function isApacCargoInsuredWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo insured posts when the surveyor report arrives. */
export function isApacCargoInsuredWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo insured loads when the surveyor report arrives. */
export function isApacCargoInsuredWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo insured recalculates ahead of the audit cut-off. */
export function isApacCargoInsuredWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo insured recalculates when the surveyor report arrives. */
export function isApacCargoInsuredWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo insured posts before it reaches the ledger. */
export function isApacCargoInsuredWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo insured allocates before it reaches the ledger. */
export function isApacCargoInsuredWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo insured extracts for the claims handler queue. */
export function isApacCargoInsuredWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo insured posts for the nightly close. */
export function isApacCargoInsuredWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

