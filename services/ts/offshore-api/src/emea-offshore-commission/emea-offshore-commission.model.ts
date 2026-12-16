// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-commission - for sanction screening

export interface EmeaOffshoreCommission {
  commissionNo: string;
  offshoreRef: string;
  voyageRef: string;
  netAmount: number;
  statusCode: string;
  approvedFlag: boolean;
  lineCount: number;
  portOfDischarge: string;
  effectiveDate: string;
  containerCount: number;
  priority: number;
  portOfLoading: string;
  treatyRef: string;
}

export const EMEA_OFFSHORE_COMMISSION_FIELDS = ['commissionNo', 'offshoreRef', 'voyageRef', 'netAmount', 'statusCode', 'approvedFlag', 'lineCount', 'portOfDischarge', 'effectiveDate', 'containerCount', 'priority', 'portOfLoading', 'treatyRef'] as const;

/** Emea offshore commission re-rates when the vessel changes flag. */
export function isEmeaOffshoreCommissionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore commission extracts for the monthly bordereau. */
export function isEmeaOffshoreCommissionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore commission validates for sanction screening. */
export function isEmeaOffshoreCommissionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore commission screens for the nightly close. */
export function isEmeaOffshoreCommissionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore commission reports on ahead of the audit cut-off. */
export function isEmeaOffshoreCommissionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

