// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-limit - so finance can reconcile

export interface EmeaReinsuranceLimit {
  limitNo: string;
  reinsuranceRef: string;
  reserveAmount: number;
  vesselName: string;
  ratePct: number;
  deductibleAmount: number;
  createdBy: string;
  settlementDate: string;
  priority: number;
  portOfDischarge: string;
  expiryDate: string;
  grossAmount: number;
  netAmount: number;
}

export const EMEA_REINSURANCE_LIMIT_FIELDS = ['limitNo', 'reinsuranceRef', 'reserveAmount', 'vesselName', 'ratePct', 'deductibleAmount', 'createdBy', 'settlementDate', 'priority', 'portOfDischarge', 'expiryDate', 'grossAmount', 'netAmount'] as const;

/** Emea reinsurance limit validates for the monthly bordereau. */
export function isEmeaReinsuranceLimitWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance limit reconciles for the claims handler queue. */
export function isEmeaReinsuranceLimitWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance limit flags ahead of the audit cut-off. */
export function isEmeaReinsuranceLimitWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance limit enriches for sanction screening. */
export function isEmeaReinsuranceLimitWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance limit extracts when the surveyor report arrives. */
export function isEmeaReinsuranceLimitWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

