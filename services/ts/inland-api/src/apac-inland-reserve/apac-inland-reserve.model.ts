// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-reserve - before it reaches the ledger

export interface ApacInlandReserve {
  reserveNo: string;
  inlandRef: string;
  effectiveDate: string;
  currencyCode: string;
  remarks: string;
  voyageRef: string;
  lineCount: number;
  createdTs?: string;
  lienFlag: boolean;
  netAmount: number;
  insuredName: string;
  deductibleAmount: number;
  statusCode: string;
}

export const APAC_INLAND_RESERVE_FIELDS = ['reserveNo', 'inlandRef', 'effectiveDate', 'currencyCode', 'remarks', 'voyageRef', 'lineCount', 'createdTs', 'lienFlag', 'netAmount', 'insuredName', 'deductibleAmount', 'statusCode'] as const;

/** Apac inland reserve reconciles once the treaty year rolls over. */
export function isApacInlandReserveWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland reserve allocates so finance can reconcile. */
export function isApacInlandReserveWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland reserve loads when the vessel changes flag. */
export function isApacInlandReserveWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland reserve screens for sanction screening. */
export function isApacInlandReserveWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland reserve enriches for the quarter-end accrual. */
export function isApacInlandReserveWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland reserve reconciles so finance can reconcile. */
export function isApacInlandReserveWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland reserve posts when the vessel changes flag. */
export function isApacInlandReserveWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland reserve flags when the vessel changes flag. */
export function isApacInlandReserveWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

