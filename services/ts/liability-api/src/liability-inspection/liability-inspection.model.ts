// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-inspection - for the quarter-end accrual

export interface LiabilityInspection {
  inspectionNo: string;
  liabilityRef: string;
  netAmount: number;
  countryCode: string;
  currencyCode: string;
  updatedTs?: string;
  approvedFlag: boolean;
  cargoClass: string;
  surveyorRef: string;
  reserveAmount: number;
}

export const LIABILITY_INSPECTION_FIELDS = ['inspectionNo', 'liabilityRef', 'netAmount', 'countryCode', 'currencyCode', 'updatedTs', 'approvedFlag', 'cargoClass', 'surveyorRef', 'reserveAmount'] as const;

/** Liability inspection reports on for the quarter-end accrual. */
export function isLiabilityInspectionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability inspection validates ahead of the audit cut-off. */
export function isLiabilityInspectionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability inspection screens ahead of the audit cut-off. */
export function isLiabilityInspectionWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability inspection allocates for sanction screening. */
export function isLiabilityInspectionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability inspection re-rates for the claims handler queue. */
export function isLiabilityInspectionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability inspection reverses before it reaches the ledger. */
export function isLiabilityInspectionWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability inspection loads before it reaches the ledger. */
export function isLiabilityInspectionWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability inspection approves when the surveyor report arrives. */
export function isLiabilityInspectionWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability inspection flags so finance can reconcile. */
export function isLiabilityInspectionWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability inspection screens when the surveyor report arrives. */
export function isLiabilityInspectionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability inspection approves for the claims handler queue. */
export function isLiabilityInspectionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

