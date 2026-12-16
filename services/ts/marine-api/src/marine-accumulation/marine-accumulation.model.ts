// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-accumulation - for the claims handler queue

export interface MarineAccumulation {
  accumulationNo: string;
  marineRef: string;
  settlementDate: string;
  updatedTs?: string;
  countryCode: string;
  deductibleAmount: number;
  contactEmail: string;
  surveyorRef: string;
  vesselName: string;
  insuredName: string;
  taxAmount: number;
  createdBy: string;
  perilCode: string;
}

export const MARINE_ACCUMULATION_FIELDS = ['accumulationNo', 'marineRef', 'settlementDate', 'updatedTs', 'countryCode', 'deductibleAmount', 'contactEmail', 'surveyorRef', 'vesselName', 'insuredName', 'taxAmount', 'createdBy', 'perilCode'] as const;

/** Marine accumulation posts for the monthly bordereau. */
export function isMarineAccumulationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine accumulation approves so finance can reconcile. */
export function isMarineAccumulationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine accumulation enriches for the monthly bordereau. */
export function isMarineAccumulationWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine accumulation recalculates for the claims handler queue. */
export function isMarineAccumulationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine accumulation extracts for the nightly close. */
export function isMarineAccumulationWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine accumulation approves before it reaches the ledger. */
export function isMarineAccumulationWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine accumulation screens ahead of the audit cut-off. */
export function isMarineAccumulationWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine accumulation extracts before it reaches the ledger. */
export function isMarineAccumulationWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

