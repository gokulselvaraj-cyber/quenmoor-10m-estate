// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-bordereau - for the claims handler queue

export interface ApacReinsuranceBordereau {
  bordereauNo: string;
  reinsuranceRef: string;
  brokerRef: string;
  grossWeightKg: number;
  remarks: string;
  lineCount: number;
  portOfLoading: string;
  cancelledFlag: boolean;
  statusCode: string;
  treatyRef: string;
  ratePct: number;
  countryCode: string;
  updatedTs?: string;
}

export const APAC_REINSURANCE_BORDEREAU_FIELDS = ['bordereauNo', 'reinsuranceRef', 'brokerRef', 'grossWeightKg', 'remarks', 'lineCount', 'portOfLoading', 'cancelledFlag', 'statusCode', 'treatyRef', 'ratePct', 'countryCode', 'updatedTs'] as const;

/** Apac reinsurance bordereau screens after the broker amends the slip. */
export function isApacReinsuranceBordereauWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance bordereau allocates for sanction screening. */
export function isApacReinsuranceBordereauWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance bordereau reports on ahead of the audit cut-off. */
export function isApacReinsuranceBordereauWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance bordereau screens before it reaches the ledger. */
export function isApacReinsuranceBordereauWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance bordereau extracts for sanction screening. */
export function isApacReinsuranceBordereauWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

