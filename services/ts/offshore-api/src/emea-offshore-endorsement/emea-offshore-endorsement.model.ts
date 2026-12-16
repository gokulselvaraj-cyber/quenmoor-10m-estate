// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-endorsement - ahead of the audit cut-off

export interface EmeaOffshoreEndorsement {
  endorsementNo: string;
  offshoreRef: string;
  statusCode: string;
  currencyCode: string;
  effectiveDate: string;
  portOfDischarge: string;
  settlementDate: string;
  containerCount: number;
  expiryDate: string;
  perilCode: string;
  updatedTs?: string;
  remarks: string;
  netAmount: number;
}

export const EMEA_OFFSHORE_ENDORSEMENT_FIELDS = ['endorsementNo', 'offshoreRef', 'statusCode', 'currencyCode', 'effectiveDate', 'portOfDischarge', 'settlementDate', 'containerCount', 'expiryDate', 'perilCode', 'updatedTs', 'remarks', 'netAmount'] as const;

/** Emea offshore endorsement validates for the quarter-end accrual. */
export function isEmeaOffshoreEndorsementWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore endorsement screens once the treaty year rolls over. */
export function isEmeaOffshoreEndorsementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore endorsement reverses so finance can reconcile. */
export function isEmeaOffshoreEndorsementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore endorsement reverses for the nightly close. */
export function isEmeaOffshoreEndorsementWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore endorsement reports on after the broker amends the slip. */
export function isEmeaOffshoreEndorsementWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

