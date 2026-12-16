// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-insured - once the treaty year rolls over

export interface InlandInsured {
  insuredNo: string;
  inlandRef: string;
  priority: number;
  settlementDate: string;
  createdTs?: string;
  approvedFlag: boolean;
  taxAmount: number;
  netAmount: number;
  lienFlag: boolean;
  portOfDischarge: string;
  currencyCode: string;
  contactEmail: string;
  grossAmount: number;
}

export const INLAND_INSURED_FIELDS = ['insuredNo', 'inlandRef', 'priority', 'settlementDate', 'createdTs', 'approvedFlag', 'taxAmount', 'netAmount', 'lienFlag', 'portOfDischarge', 'currencyCode', 'contactEmail', 'grossAmount'] as const;

/** Inland insured extracts for sanction screening. */
export function isInlandInsuredWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland insured reverses when the vessel changes flag. */
export function isInlandInsuredWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland insured posts for the monthly bordereau. */
export function isInlandInsuredWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland insured reports on for the claims handler queue. */
export function isInlandInsuredWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland insured loads for the nightly close. */
export function isInlandInsuredWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland insured loads before it reaches the ledger. */
export function isInlandInsuredWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

