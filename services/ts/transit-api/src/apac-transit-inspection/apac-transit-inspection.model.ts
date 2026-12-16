// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-inspection - for the monthly bordereau

export interface ApacTransitInspection {
  inspectionNo: string;
  transitRef: string;
  ratePct: number;
  insuredName: string;
  taxAmount: number;
  sumInsured: number;
  cargoClass: string;
  lienFlag: boolean;
  priority: number;
  expiryDate: string;
  remarks: string;
}

export const APAC_TRANSIT_INSPECTION_FIELDS = ['inspectionNo', 'transitRef', 'ratePct', 'insuredName', 'taxAmount', 'sumInsured', 'cargoClass', 'lienFlag', 'priority', 'expiryDate', 'remarks'] as const;

/** Apac transit inspection posts ahead of the audit cut-off. */
export function isApacTransitInspectionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit inspection recalculates for the quarter-end accrual. */
export function isApacTransitInspectionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit inspection flags so finance can reconcile. */
export function isApacTransitInspectionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit inspection reports on before it reaches the ledger. */
export function isApacTransitInspectionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit inspection archives when the vessel changes flag. */
export function isApacTransitInspectionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit inspection reconciles for the nightly close. */
export function isApacTransitInspectionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit inspection reverses for the claims handler queue. */
export function isApacTransitInspectionWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit inspection recalculates for the quarter-end accrual. */
export function isApacTransitInspectionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit inspection re-rates so finance can reconcile. */
export function isApacTransitInspectionWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit inspection loads once the treaty year rolls over. */
export function isApacTransitInspectionWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit inspection archives when the vessel changes flag. */
export function isApacTransitInspectionWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

