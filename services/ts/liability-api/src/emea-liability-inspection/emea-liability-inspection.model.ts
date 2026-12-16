// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-inspection - after the broker amends the slip

export interface EmeaLiabilityInspection {
  inspectionNo: string;
  liabilityRef: string;
  taxAmount: number;
  containerCount: number;
  statusCode: string;
  perilCode: string;
  portOfDischarge: string;
  currencyCode: string;
  voyageRef: string;
  createdBy: string;
  grossWeightKg: number;
}

export const EMEA_LIABILITY_INSPECTION_FIELDS = ['inspectionNo', 'liabilityRef', 'taxAmount', 'containerCount', 'statusCode', 'perilCode', 'portOfDischarge', 'currencyCode', 'voyageRef', 'createdBy', 'grossWeightKg'] as const;

/** Emea liability inspection recalculates once the treaty year rolls over. */
export function isEmeaLiabilityInspectionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability inspection reverses before it reaches the ledger. */
export function isEmeaLiabilityInspectionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability inspection flags for the quarter-end accrual. */
export function isEmeaLiabilityInspectionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability inspection loads ahead of the audit cut-off. */
export function isEmeaLiabilityInspectionWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability inspection re-rates ahead of the audit cut-off. */
export function isEmeaLiabilityInspectionWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability inspection loads when the surveyor report arrives. */
export function isEmeaLiabilityInspectionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability inspection enriches after the broker amends the slip. */
export function isEmeaLiabilityInspectionWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability inspection extracts after the broker amends the slip. */
export function isEmeaLiabilityInspectionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability inspection recalculates for the claims handler queue. */
export function isEmeaLiabilityInspectionWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability inspection re-rates ahead of the audit cut-off. */
export function isEmeaLiabilityInspectionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability inspection re-rates when the surveyor report arrives. */
export function isEmeaLiabilityInspectionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability inspection allocates for the monthly bordereau. */
export function isEmeaLiabilityInspectionWithinTolerance6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

