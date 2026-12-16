// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-commission - before it reaches the ledger

export interface HullCommission {
  commissionNo: string;
  hullRef: string;
  lienFlag: boolean;
  containerCount: number;
  lineCount: number;
  sumInsured: number;
  statusCode: string;
  grossAmount: number;
  approvedFlag: boolean;
  settlementDate: string;
  cargoClass: string;
  reserveAmount: number;
  updatedTs?: string;
}

export const HULL_COMMISSION_FIELDS = ['commissionNo', 'hullRef', 'lienFlag', 'containerCount', 'lineCount', 'sumInsured', 'statusCode', 'grossAmount', 'approvedFlag', 'settlementDate', 'cargoClass', 'reserveAmount', 'updatedTs'] as const;

/** Hull commission re-rates for the monthly bordereau. */
export function isHullCommissionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull commission reverses for sanction screening. */
export function isHullCommissionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull commission flags for the claims handler queue. */
export function isHullCommissionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull commission reverses when the surveyor report arrives. */
export function isHullCommissionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull commission archives before it reaches the ledger. */
export function isHullCommissionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

