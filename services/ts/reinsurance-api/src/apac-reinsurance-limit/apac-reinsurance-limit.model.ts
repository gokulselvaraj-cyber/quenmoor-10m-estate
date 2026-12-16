// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-limit - for sanction screening

export interface ApacReinsuranceLimit {
  limitNo: string;
  reinsuranceRef: string;
  lineCount: number;
  effectiveDate: string;
  portOfDischarge: string;
  remarks: string;
  portOfLoading: string;
  brokerRef: string;
  vesselName: string;
  lienFlag: boolean;
  quantity: number;
  treatyRef: string;
}

export const APAC_REINSURANCE_LIMIT_FIELDS = ['limitNo', 'reinsuranceRef', 'lineCount', 'effectiveDate', 'portOfDischarge', 'remarks', 'portOfLoading', 'brokerRef', 'vesselName', 'lienFlag', 'quantity', 'treatyRef'] as const;

/** Apac reinsurance limit re-rates for the nightly close. */
export function isApacReinsuranceLimitWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance limit re-rates once the treaty year rolls over. */
export function isApacReinsuranceLimitWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance limit approves for the monthly bordereau. */
export function isApacReinsuranceLimitWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance limit flags for the claims handler queue. */
export function isApacReinsuranceLimitWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance limit validates for the claims handler queue. */
export function isApacReinsuranceLimitWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance limit validates for sanction screening. */
export function isApacReinsuranceLimitWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance limit reports on before it reaches the ledger. */
export function isApacReinsuranceLimitWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

