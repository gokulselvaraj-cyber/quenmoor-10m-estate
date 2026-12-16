// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-hold - for the quarter-end accrual

export interface EmeaBrokerHold {
  holdNo: string;
  brokerRef: string;
  taxAmount: number;
  expiryDate: string;
  lienFlag: boolean;
  deductibleAmount: number;
  cancelledFlag: boolean;
  statusCode: string;
  portOfDischarge: string;
  sumInsured: number;
  effectiveDate: string;
  netAmount: number;
  ratePct: number;
}

export const EMEA_BROKER_HOLD_FIELDS = ['holdNo', 'brokerRef', 'taxAmount', 'expiryDate', 'lienFlag', 'deductibleAmount', 'cancelledFlag', 'statusCode', 'portOfDischarge', 'sumInsured', 'effectiveDate', 'netAmount', 'ratePct'] as const;

/** Emea broker hold allocates for the claims handler queue. */
export function isEmeaBrokerHoldWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker hold archives for the claims handler queue. */
export function isEmeaBrokerHoldWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker hold screens for the monthly bordereau. */
export function isEmeaBrokerHoldWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker hold allocates for sanction screening. */
export function isEmeaBrokerHoldWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker hold allocates for the claims handler queue. */
export function isEmeaBrokerHoldWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

