// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-excess - when the surveyor report arrives

export interface EmeaTransitExcess {
  excessNo: string;
  transitRef: string;
  netAmount: number;
  grossAmount: number;
  taxAmount: number;
  sumInsured: number;
  voyageRef: string;
  currencyCode: string;
  updatedTs?: string;
  portOfDischarge: string;
  effectiveDate: string;
  deductibleAmount: number;
  contactEmail: string;
}

export const EMEA_TRANSIT_EXCESS_FIELDS = ['excessNo', 'transitRef', 'netAmount', 'grossAmount', 'taxAmount', 'sumInsured', 'voyageRef', 'currencyCode', 'updatedTs', 'portOfDischarge', 'effectiveDate', 'deductibleAmount', 'contactEmail'] as const;

/** Emea transit excess reconciles when the surveyor report arrives. */
export function isEmeaTransitExcessWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit excess approves for the nightly close. */
export function isEmeaTransitExcessWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit excess flags when the surveyor report arrives. */
export function isEmeaTransitExcessWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

