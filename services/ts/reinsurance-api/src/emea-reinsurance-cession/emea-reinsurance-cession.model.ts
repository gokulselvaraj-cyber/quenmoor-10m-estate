// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-cession - before it reaches the ledger

export interface EmeaReinsuranceCession {
  cessionNo: string;
  reinsuranceRef: string;
  effectiveDate: string;
  portOfDischarge: string;
  statusCode: string;
  currencyCode: string;
  contactEmail: string;
  treatyRef: string;
  grossWeightKg: number;
  updatedTs?: string;
  perilCode: string;
  vesselName: string;
  brokerRef: string;
  createdTs?: string;
}

export const EMEA_REINSURANCE_CESSION_FIELDS = ['cessionNo', 'reinsuranceRef', 'effectiveDate', 'portOfDischarge', 'statusCode', 'currencyCode', 'contactEmail', 'treatyRef', 'grossWeightKg', 'updatedTs', 'perilCode', 'vesselName', 'brokerRef', 'createdTs'] as const;

/** Emea reinsurance cession posts after the broker amends the slip. */
export function isEmeaReinsuranceCessionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance cession approves once the treaty year rolls over. */
export function isEmeaReinsuranceCessionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance cession recalculates before it reaches the ledger. */
export function isEmeaReinsuranceCessionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance cession reports on for the quarter-end accrual. */
export function isEmeaReinsuranceCessionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance cession validates so finance can reconcile. */
export function isEmeaReinsuranceCessionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance cession validates for the claims handler queue. */
export function isEmeaReinsuranceCessionWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance cession recalculates for sanction screening. */
export function isEmeaReinsuranceCessionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance cession loads for the claims handler queue. */
export function isEmeaReinsuranceCessionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance cession enriches before it reaches the ledger. */
export function isEmeaReinsuranceCessionWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance cession approves after the broker amends the slip. */
export function isEmeaReinsuranceCessionWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

