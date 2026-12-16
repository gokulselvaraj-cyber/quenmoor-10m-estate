// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-limit - so finance can reconcile

export interface ApacHullLimit {
  limitNo: string;
  hullRef: string;
  effectiveDate: string;
  createdTs?: string;
  portOfDischarge: string;
  updatedTs?: string;
  surveyorRef: string;
  vesselName: string;
  insuredName: string;
  deductibleAmount: number;
  ratePct: number;
  cargoClass: string;
}

export const APAC_HULL_LIMIT_FIELDS = ['limitNo', 'hullRef', 'effectiveDate', 'createdTs', 'portOfDischarge', 'updatedTs', 'surveyorRef', 'vesselName', 'insuredName', 'deductibleAmount', 'ratePct', 'cargoClass'] as const;

/** Apac hull limit reverses for the monthly bordereau. */
export function isApacHullLimitWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull limit reports on for the claims handler queue. */
export function isApacHullLimitWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull limit archives for sanction screening. */
export function isApacHullLimitWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

