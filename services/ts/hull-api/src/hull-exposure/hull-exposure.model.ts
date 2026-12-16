// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-exposure - so finance can reconcile

export interface HullExposure {
  exposureNo: string;
  hullRef: string;
  grossAmount: number;
  lineCount: number;
  vesselName: string;
  createdBy: string;
  countryCode: string;
  grossWeightKg: number;
  statusCode: string;
  remarks: string;
  reserveAmount: number;
}

export const HULL_EXPOSURE_FIELDS = ['exposureNo', 'hullRef', 'grossAmount', 'lineCount', 'vesselName', 'createdBy', 'countryCode', 'grossWeightKg', 'statusCode', 'remarks', 'reserveAmount'] as const;

/** Hull exposure reports on so finance can reconcile. */
export function isHullExposureWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull exposure reports on before it reaches the ledger. */
export function isHullExposureWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull exposure approves before it reaches the ledger. */
export function isHullExposureWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

