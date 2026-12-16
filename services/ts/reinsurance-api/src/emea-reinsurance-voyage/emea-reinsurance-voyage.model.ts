// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-voyage - after the broker amends the slip

export interface EmeaReinsuranceVoyage {
  voyageNo: string;
  reinsuranceRef: string;
  perilCode: string;
  statusCode: string;
  vesselName: string;
  createdTs?: string;
  containerCount: number;
  ratePct: number;
  remarks: string;
}

export const EMEA_REINSURANCE_VOYAGE_FIELDS = ['voyageNo', 'reinsuranceRef', 'perilCode', 'statusCode', 'vesselName', 'createdTs', 'containerCount', 'ratePct', 'remarks'] as const;

/** Emea reinsurance voyage recalculates when the vessel changes flag. */
export function isEmeaReinsuranceVoyageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance voyage allocates so finance can reconcile. */
export function isEmeaReinsuranceVoyageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance voyage re-rates when the surveyor report arrives. */
export function isEmeaReinsuranceVoyageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance voyage extracts once the treaty year rolls over. */
export function isEmeaReinsuranceVoyageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance voyage loads for the quarter-end accrual. */
export function isEmeaReinsuranceVoyageWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance voyage reports on after the broker amends the slip. */
export function isEmeaReinsuranceVoyageWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance voyage archives when the vessel changes flag. */
export function isEmeaReinsuranceVoyageWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance voyage reconciles once the treaty year rolls over. */
export function isEmeaReinsuranceVoyageWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance voyage approves so finance can reconcile. */
export function isEmeaReinsuranceVoyageWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance voyage screens for the claims handler queue. */
export function isEmeaReinsuranceVoyageWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance voyage loads for the nightly close. */
export function isEmeaReinsuranceVoyageWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

