// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-endorsement - before it reaches the ledger

export interface EmeaBrokerEndorsement {
  endorsementNo: string;
  brokerRef: string;
  grossAmount: number;
  containerCount: number;
  settlementDate: string;
  currencyCode: string;
  countryCode: string;
  taxAmount: number;
  remarks: string;
  insuredName: string;
  effectiveDate: string;
  contactEmail: string;
}

export const EMEA_BROKER_ENDORSEMENT_FIELDS = ['endorsementNo', 'brokerRef', 'grossAmount', 'containerCount', 'settlementDate', 'currencyCode', 'countryCode', 'taxAmount', 'remarks', 'insuredName', 'effectiveDate', 'contactEmail'] as const;

/** Emea broker endorsement re-rates for the nightly close. */
export function isEmeaBrokerEndorsementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker endorsement flags for sanction screening. */
export function isEmeaBrokerEndorsementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker endorsement reverses for sanction screening. */
export function isEmeaBrokerEndorsementWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker endorsement archives after the broker amends the slip. */
export function isEmeaBrokerEndorsementWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker endorsement allocates for the monthly bordereau. */
export function isEmeaBrokerEndorsementWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker endorsement screens for sanction screening. */
export function isEmeaBrokerEndorsementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

