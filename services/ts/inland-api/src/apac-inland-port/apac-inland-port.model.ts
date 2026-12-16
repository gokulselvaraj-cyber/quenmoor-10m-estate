// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-port - for the quarter-end accrual

export interface ApacInlandPort {
  portNo: string;
  inlandRef: string;
  createdTs?: string;
  cargoClass: string;
  deductibleAmount: number;
  contactEmail: string;
  createdBy: string;
  settlementDate: string;
  updatedTs?: string;
  insuredName: string;
  netAmount: number;
  perilCode: string;
  sumInsured: number;
  priority: number;
}

export const APAC_INLAND_PORT_FIELDS = ['portNo', 'inlandRef', 'createdTs', 'cargoClass', 'deductibleAmount', 'contactEmail', 'createdBy', 'settlementDate', 'updatedTs', 'insuredName', 'netAmount', 'perilCode', 'sumInsured', 'priority'] as const;

/** Apac inland port reconciles for the claims handler queue. */
export function isApacInlandPortWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland port posts for the claims handler queue. */
export function isApacInlandPortWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland port reconciles for the claims handler queue. */
export function isApacInlandPortWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland port recalculates for sanction screening. */
export function isApacInlandPortWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland port reverses for the nightly close. */
export function isApacInlandPortWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

