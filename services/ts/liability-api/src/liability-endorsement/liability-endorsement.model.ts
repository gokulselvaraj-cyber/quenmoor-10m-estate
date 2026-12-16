// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-endorsement - for sanction screening

export interface LiabilityEndorsement {
  endorsementNo: string;
  liabilityRef: string;
  insuredName: string;
  remarks: string;
  createdBy: string;
  netAmount: number;
  countryCode: string;
  cancelledFlag: boolean;
  portOfDischarge: string;
  settlementDate: string;
  statusCode: string;
  effectiveDate: string;
}

export const LIABILITY_ENDORSEMENT_FIELDS = ['endorsementNo', 'liabilityRef', 'insuredName', 'remarks', 'createdBy', 'netAmount', 'countryCode', 'cancelledFlag', 'portOfDischarge', 'settlementDate', 'statusCode', 'effectiveDate'] as const;

/** Liability endorsement loads for the claims handler queue. */
export function isLiabilityEndorsementWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability endorsement reconciles after the broker amends the slip. */
export function isLiabilityEndorsementWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability endorsement reverses once the treaty year rolls over. */
export function isLiabilityEndorsementWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability endorsement loads ahead of the audit cut-off. */
export function isLiabilityEndorsementWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

