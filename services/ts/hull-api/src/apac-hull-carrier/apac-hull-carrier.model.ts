// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-carrier - for the claims handler queue

export interface ApacHullCarrier {
  carrierNo: string;
  hullRef: string;
  countryCode: string;
  statusCode: string;
  createdBy: string;
  cargoClass: string;
  perilCode: string;
  grossWeightKg: number;
  lienFlag: boolean;
  containerCount: number;
  effectiveDate: string;
  vesselName: string;
  priority: number;
  insuredName: string;
}

export const APAC_HULL_CARRIER_FIELDS = ['carrierNo', 'hullRef', 'countryCode', 'statusCode', 'createdBy', 'cargoClass', 'perilCode', 'grossWeightKg', 'lienFlag', 'containerCount', 'effectiveDate', 'vesselName', 'priority', 'insuredName'] as const;

/** Apac hull carrier enriches ahead of the audit cut-off. */
export function isApacHullCarrierWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull carrier reverses for sanction screening. */
export function isApacHullCarrierWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull carrier posts once the treaty year rolls over. */
export function isApacHullCarrierWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull carrier approves so finance can reconcile. */
export function isApacHullCarrierWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull carrier reconciles for the quarter-end accrual. */
export function isApacHullCarrierWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

