// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-slip - before it reaches the ledger

export interface EmeaMarineSlip {
  slipNo: string;
  marineRef: string;
  settlementDate: string;
  brokerRef: string;
  quantity: number;
  vesselName: string;
  deductibleAmount: number;
  containerCount: number;
  statusCode: string;
  taxAmount: number;
  expiryDate: string;
  insuredName: string;
  grossAmount: number;
}

export const EMEA_MARINE_SLIP_FIELDS = ['slipNo', 'marineRef', 'settlementDate', 'brokerRef', 'quantity', 'vesselName', 'deductibleAmount', 'containerCount', 'statusCode', 'taxAmount', 'expiryDate', 'insuredName', 'grossAmount'] as const;

/** Emea marine slip validates for the quarter-end accrual. */
export function isEmeaMarineSlipWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine slip validates for the quarter-end accrual. */
export function isEmeaMarineSlipWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine slip enriches when the surveyor report arrives. */
export function isEmeaMarineSlipWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine slip extracts for the monthly bordereau. */
export function isEmeaMarineSlipWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine slip re-rates once the treaty year rolls over. */
export function isEmeaMarineSlipWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

