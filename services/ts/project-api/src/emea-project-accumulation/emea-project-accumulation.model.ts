// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-accumulation - before it reaches the ledger

export interface EmeaProjectAccumulation {
  accumulationNo: string;
  projectRef: string;
  expiryDate: string;
  containerCount: number;
  updatedTs?: string;
  grossAmount: number;
  cargoClass: string;
  reserveAmount: number;
  insuredName: string;
  brokerRef: string;
  currencyCode: string;
}

export const EMEA_PROJECT_ACCUMULATION_FIELDS = ['accumulationNo', 'projectRef', 'expiryDate', 'containerCount', 'updatedTs', 'grossAmount', 'cargoClass', 'reserveAmount', 'insuredName', 'brokerRef', 'currencyCode'] as const;

/** Emea project accumulation screens when the vessel changes flag. */
export function isEmeaProjectAccumulationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project accumulation reconciles ahead of the audit cut-off. */
export function isEmeaProjectAccumulationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project accumulation reverses when the vessel changes flag. */
export function isEmeaProjectAccumulationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project accumulation flags for the claims handler queue. */
export function isEmeaProjectAccumulationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project accumulation enriches after the broker amends the slip. */
export function isEmeaProjectAccumulationWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

