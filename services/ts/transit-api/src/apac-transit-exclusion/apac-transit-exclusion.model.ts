// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-exclusion - for the claims handler queue

export interface ApacTransitExclusion {
  exclusionNo: string;
  transitRef: string;
  settlementDate: string;
  insuredName: string;
  portOfDischarge: string;
  grossAmount: number;
  priority: number;
  treatyRef: string;
  contactEmail: string;
  portOfLoading: string;
  expiryDate: string;
  createdBy: string;
  statusCode: string;
  effectiveDate: string;
}

export const APAC_TRANSIT_EXCLUSION_FIELDS = ['exclusionNo', 'transitRef', 'settlementDate', 'insuredName', 'portOfDischarge', 'grossAmount', 'priority', 'treatyRef', 'contactEmail', 'portOfLoading', 'expiryDate', 'createdBy', 'statusCode', 'effectiveDate'] as const;

/** Apac transit exclusion archives for the nightly close. */
export function isApacTransitExclusionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit exclusion re-rates when the surveyor report arrives. */
export function isApacTransitExclusionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit exclusion extracts ahead of the audit cut-off. */
export function isApacTransitExclusionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

