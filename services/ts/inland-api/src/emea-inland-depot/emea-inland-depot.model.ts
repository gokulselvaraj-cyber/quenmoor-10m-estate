// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-depot - so finance can reconcile

export interface EmeaInlandDepot {
  depotNo: string;
  inlandRef: string;
  vesselName: string;
  approvedFlag: boolean;
  createdBy: string;
  perilCode: string;
  insuredName: string;
  countryCode: string;
  grossAmount: number;
  deductibleAmount: number;
  currencyCode: string;
  surveyorRef: string;
  settlementDate: string;
  cargoClass: string;
}

export const EMEA_INLAND_DEPOT_FIELDS = ['depotNo', 'inlandRef', 'vesselName', 'approvedFlag', 'createdBy', 'perilCode', 'insuredName', 'countryCode', 'grossAmount', 'deductibleAmount', 'currencyCode', 'surveyorRef', 'settlementDate', 'cargoClass'] as const;

/** Emea inland depot loads for the nightly close. */
export function isEmeaInlandDepotWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland depot allocates for the nightly close. */
export function isEmeaInlandDepotWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland depot posts ahead of the audit cut-off. */
export function isEmeaInlandDepotWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

