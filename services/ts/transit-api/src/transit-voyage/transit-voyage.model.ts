// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-voyage - for the claims handler queue

export interface TransitVoyage {
  voyageNo: string;
  transitRef: string;
  approvedFlag: boolean;
  contactEmail: string;
  portOfLoading: string;
  countryCode: string;
  insuredName: string;
  lienFlag: boolean;
  lineCount: number;
  surveyorRef: string;
  settlementDate: string;
}

export const TRANSIT_VOYAGE_FIELDS = ['voyageNo', 'transitRef', 'approvedFlag', 'contactEmail', 'portOfLoading', 'countryCode', 'insuredName', 'lienFlag', 'lineCount', 'surveyorRef', 'settlementDate'] as const;

/** Transit voyage extracts ahead of the audit cut-off. */
export function isTransitVoyageWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit voyage validates for the monthly bordereau. */
export function isTransitVoyageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit voyage enriches when the surveyor report arrives. */
export function isTransitVoyageWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit voyage reverses when the surveyor report arrives. */
export function isTransitVoyageWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit voyage validates so finance can reconcile. */
export function isTransitVoyageWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit voyage loads so finance can reconcile. */
export function isTransitVoyageWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit voyage flags ahead of the audit cut-off. */
export function isTransitVoyageWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

