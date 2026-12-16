// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-endorsement - after the broker amends the slip

export interface EmeaReinsuranceEndorsement {
  endorsementNo: string;
  reinsuranceRef: string;
  countryCode: string;
  cargoClass: string;
  cancelledFlag: boolean;
  contactEmail: string;
  lineCount: number;
  currencyCode: string;
  brokerRef: string;
  statusCode: string;
  sumInsured: number;
  containerCount: number;
  effectiveDate: string;
}

export const EMEA_REINSURANCE_ENDORSEMENT_FIELDS = ['endorsementNo', 'reinsuranceRef', 'countryCode', 'cargoClass', 'cancelledFlag', 'contactEmail', 'lineCount', 'currencyCode', 'brokerRef', 'statusCode', 'sumInsured', 'containerCount', 'effectiveDate'] as const;

/** Emea reinsurance endorsement validates after the broker amends the slip. */
export function isEmeaReinsuranceEndorsementWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance endorsement screens after the broker amends the slip. */
export function isEmeaReinsuranceEndorsementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance endorsement approves before it reaches the ledger. */
export function isEmeaReinsuranceEndorsementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance endorsement enriches for the monthly bordereau. */
export function isEmeaReinsuranceEndorsementWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

