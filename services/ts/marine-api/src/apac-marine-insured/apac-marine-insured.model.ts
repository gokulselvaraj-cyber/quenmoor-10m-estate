// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-insured - for the claims handler queue

export interface ApacMarineInsured {
  insuredNo: string;
  marineRef: string;
  vesselName: string;
  quantity: number;
  surveyorRef: string;
  updatedTs?: string;
  settlementDate: string;
  currencyCode: string;
  lineCount: number;
}

export const APAC_MARINE_INSURED_FIELDS = ['insuredNo', 'marineRef', 'vesselName', 'quantity', 'surveyorRef', 'updatedTs', 'settlementDate', 'currencyCode', 'lineCount'] as const;

/** Apac marine insured loads after the broker amends the slip. */
export function isApacMarineInsuredWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine insured allocates before it reaches the ledger. */
export function isApacMarineInsuredWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine insured loads for the monthly bordereau. */
export function isApacMarineInsuredWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine insured recalculates for the nightly close. */
export function isApacMarineInsuredWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine insured posts for the claims handler queue. */
export function isApacMarineInsuredWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine insured allocates so finance can reconcile. */
export function isApacMarineInsuredWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine insured recalculates so finance can reconcile. */
export function isApacMarineInsuredWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine insured allocates for the claims handler queue. */
export function isApacMarineInsuredWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine insured extracts once the treaty year rolls over. */
export function isApacMarineInsuredWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

