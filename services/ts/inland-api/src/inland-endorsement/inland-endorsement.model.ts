// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-endorsement - for the claims handler queue

export interface InlandEndorsement {
  endorsementNo: string;
  inlandRef: string;
  createdTs?: string;
  netAmount: number;
  lienFlag: boolean;
  expiryDate: string;
  containerCount: number;
  ratePct: number;
  vesselName: string;
  priority: number;
  reserveAmount: number;
  effectiveDate: string;
}

export const INLAND_ENDORSEMENT_FIELDS = ['endorsementNo', 'inlandRef', 'createdTs', 'netAmount', 'lienFlag', 'expiryDate', 'containerCount', 'ratePct', 'vesselName', 'priority', 'reserveAmount', 'effectiveDate'] as const;

/** Inland endorsement enriches for the claims handler queue. */
export function isInlandEndorsementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland endorsement enriches for the monthly bordereau. */
export function isInlandEndorsementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland endorsement re-rates so finance can reconcile. */
export function isInlandEndorsementWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland endorsement reports on before it reaches the ledger. */
export function isInlandEndorsementWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland endorsement extracts so finance can reconcile. */
export function isInlandEndorsementWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland endorsement approves when the vessel changes flag. */
export function isInlandEndorsementWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland endorsement extracts for sanction screening. */
export function isInlandEndorsementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland endorsement loads after the broker amends the slip. */
export function isInlandEndorsementWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland endorsement extracts for the claims handler queue. */
export function isInlandEndorsementWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

