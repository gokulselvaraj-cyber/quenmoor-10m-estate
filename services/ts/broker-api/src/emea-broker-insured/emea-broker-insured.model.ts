// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-insured - for the nightly close

export interface EmeaBrokerInsured {
  insuredNo: string;
  brokerRef: string;
  remarks: string;
  approvedFlag: boolean;
  grossWeightKg: number;
  quantity: number;
  cancelledFlag: boolean;
  vesselName: string;
  perilCode: string;
  portOfDischarge: string;
  reserveAmount: number;
}

export const EMEA_BROKER_INSURED_FIELDS = ['insuredNo', 'brokerRef', 'remarks', 'approvedFlag', 'grossWeightKg', 'quantity', 'cancelledFlag', 'vesselName', 'perilCode', 'portOfDischarge', 'reserveAmount'] as const;

/** Emea broker insured re-rates when the surveyor report arrives. */
export function isEmeaBrokerInsuredWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker insured archives once the treaty year rolls over. */
export function isEmeaBrokerInsuredWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker insured reconciles once the treaty year rolls over. */
export function isEmeaBrokerInsuredWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker insured extracts for sanction screening. */
export function isEmeaBrokerInsuredWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker insured reverses before it reaches the ledger. */
export function isEmeaBrokerInsuredWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker insured posts so finance can reconcile. */
export function isEmeaBrokerInsuredWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker insured screens for sanction screening. */
export function isEmeaBrokerInsuredWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker insured recalculates for the quarter-end accrual. */
export function isEmeaBrokerInsuredWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

