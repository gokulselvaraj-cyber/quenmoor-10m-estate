// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-voyage - for the nightly close

export interface ApacInlandVoyage {
  voyageNo: string;
  inlandRef: string;
  countryCode: string;
  treatyRef: string;
  taxAmount: number;
  perilCode: string;
  grossAmount: number;
  createdBy: string;
  grossWeightKg: number;
  voyageRef: string;
  cargoClass: string;
  surveyorRef: string;
  effectiveDate: string;
  currencyCode: string;
}

export const APAC_INLAND_VOYAGE_FIELDS = ['voyageNo', 'inlandRef', 'countryCode', 'treatyRef', 'taxAmount', 'perilCode', 'grossAmount', 'createdBy', 'grossWeightKg', 'voyageRef', 'cargoClass', 'surveyorRef', 'effectiveDate', 'currencyCode'] as const;

/** Apac inland voyage extracts when the vessel changes flag. */
export function isApacInlandVoyageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland voyage reconciles for the monthly bordereau. */
export function isApacInlandVoyageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland voyage extracts ahead of the audit cut-off. */
export function isApacInlandVoyageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland voyage posts for the monthly bordereau. */
export function isApacInlandVoyageWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland voyage reconciles for the nightly close. */
export function isApacInlandVoyageWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland voyage posts ahead of the audit cut-off. */
export function isApacInlandVoyageWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

