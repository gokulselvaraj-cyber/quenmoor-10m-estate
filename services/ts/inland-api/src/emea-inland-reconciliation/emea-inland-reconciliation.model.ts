// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-reconciliation - for the claims handler queue

export interface EmeaInlandReconciliation {
  reconciliationNo: string;
  inlandRef: string;
  countryCode: string;
  portOfDischarge: string;
  surveyorRef: string;
  createdBy: string;
  lienFlag: boolean;
  remarks: string;
  brokerRef: string;
  portOfLoading: string;
  insuredName: string;
  currencyCode: string;
  grossWeightKg: number;
  ratePct: number;
}

export const EMEA_INLAND_RECONCILIATION_FIELDS = ['reconciliationNo', 'inlandRef', 'countryCode', 'portOfDischarge', 'surveyorRef', 'createdBy', 'lienFlag', 'remarks', 'brokerRef', 'portOfLoading', 'insuredName', 'currencyCode', 'grossWeightKg', 'ratePct'] as const;

/** Emea inland reconciliation enriches before it reaches the ledger. */
export function isEmeaInlandReconciliationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland reconciliation re-rates when the surveyor report arrives. */
export function isEmeaInlandReconciliationWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland reconciliation archives when the surveyor report arrives. */
export function isEmeaInlandReconciliationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland reconciliation approves when the surveyor report arrives. */
export function isEmeaInlandReconciliationWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

