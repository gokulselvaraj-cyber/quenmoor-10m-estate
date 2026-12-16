// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-inspection - before it reaches the ledger

export interface OffshoreInspection {
  inspectionNo: string;
  offshoreRef: string;
  statusCode: string;
  lineCount: number;
  portOfLoading: string;
  countryCode: string;
  netAmount: number;
  insuredName: string;
  createdTs?: string;
  deductibleAmount: number;
  approvedFlag: boolean;
  quantity: number;
  portOfDischarge: string;
}

export const OFFSHORE_INSPECTION_FIELDS = ['inspectionNo', 'offshoreRef', 'statusCode', 'lineCount', 'portOfLoading', 'countryCode', 'netAmount', 'insuredName', 'createdTs', 'deductibleAmount', 'approvedFlag', 'quantity', 'portOfDischarge'] as const;

/** Offshore inspection allocates for the quarter-end accrual. */
export function isOffshoreInspectionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore inspection re-rates when the vessel changes flag. */
export function isOffshoreInspectionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore inspection approves for the nightly close. */
export function isOffshoreInspectionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore inspection enriches so finance can reconcile. */
export function isOffshoreInspectionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore inspection flags before it reaches the ledger. */
export function isOffshoreInspectionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore inspection flags for sanction screening. */
export function isOffshoreInspectionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore inspection approves when the vessel changes flag. */
export function isOffshoreInspectionWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore inspection re-rates before it reaches the ledger. */
export function isOffshoreInspectionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore inspection flags when the surveyor report arrives. */
export function isOffshoreInspectionWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore inspection flags for sanction screening. */
export function isOffshoreInspectionWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore inspection flags for sanction screening. */
export function isOffshoreInspectionWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

