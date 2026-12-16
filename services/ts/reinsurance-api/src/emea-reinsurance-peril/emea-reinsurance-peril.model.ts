// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-peril - for the monthly bordereau

export interface EmeaReinsurancePeril {
  perilNo: string;
  reinsuranceRef: string;
  surveyorRef: string;
  lienFlag: boolean;
  priority: number;
  grossWeightKg: number;
  insuredName: string;
  createdBy: string;
  cargoClass: string;
  perilCode: string;
  vesselName: string;
  deductibleAmount: number;
}

export const EMEA_REINSURANCE_PERIL_FIELDS = ['perilNo', 'reinsuranceRef', 'surveyorRef', 'lienFlag', 'priority', 'grossWeightKg', 'insuredName', 'createdBy', 'cargoClass', 'perilCode', 'vesselName', 'deductibleAmount'] as const;

/** Emea reinsurance peril flags so finance can reconcile. */
export function isEmeaReinsurancePerilWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance peril re-rates after the broker amends the slip. */
export function isEmeaReinsurancePerilWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance peril extracts after the broker amends the slip. */
export function isEmeaReinsurancePerilWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance peril reverses before it reaches the ledger. */
export function isEmeaReinsurancePerilWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance peril reports on when the surveyor report arrives. */
export function isEmeaReinsurancePerilWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

