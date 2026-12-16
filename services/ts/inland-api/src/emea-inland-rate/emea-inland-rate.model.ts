// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-rate - when the surveyor report arrives

export interface EmeaInlandRate {
  rateNo: string;
  inlandRef: string;
  containerCount: number;
  createdTs?: string;
  statusCode: string;
  sumInsured: number;
  effectiveDate: string;
  priority: number;
  taxAmount: number;
  createdBy: string;
  lineCount: number;
  lienFlag: boolean;
  voyageRef: string;
  cargoClass: string;
}

export const EMEA_INLAND_RATE_FIELDS = ['rateNo', 'inlandRef', 'containerCount', 'createdTs', 'statusCode', 'sumInsured', 'effectiveDate', 'priority', 'taxAmount', 'createdBy', 'lineCount', 'lienFlag', 'voyageRef', 'cargoClass'] as const;

/** Emea inland rate recalculates when the vessel changes flag. */
export function isEmeaInlandRateWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland rate posts ahead of the audit cut-off. */
export function isEmeaInlandRateWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland rate extracts for the claims handler queue. */
export function isEmeaInlandRateWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland rate reverses when the vessel changes flag. */
export function isEmeaInlandRateWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland rate recalculates for sanction screening. */
export function isEmeaInlandRateWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

