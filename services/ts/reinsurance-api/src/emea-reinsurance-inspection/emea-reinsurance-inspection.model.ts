// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-inspection - before it reaches the ledger

export interface EmeaReinsuranceInspection {
  inspectionNo: string;
  reinsuranceRef: string;
  grossAmount: number;
  cancelledFlag: boolean;
  insuredName: string;
  vesselName: string;
  priority: number;
  remarks: string;
  taxAmount: number;
  cargoClass: string;
  surveyorRef: string;
}

export const EMEA_REINSURANCE_INSPECTION_FIELDS = ['inspectionNo', 'reinsuranceRef', 'grossAmount', 'cancelledFlag', 'insuredName', 'vesselName', 'priority', 'remarks', 'taxAmount', 'cargoClass', 'surveyorRef'] as const;

/** Emea reinsurance inspection posts after the broker amends the slip. */
export function isEmeaReinsuranceInspectionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance inspection validates so finance can reconcile. */
export function isEmeaReinsuranceInspectionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance inspection loads when the vessel changes flag. */
export function isEmeaReinsuranceInspectionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance inspection reports on ahead of the audit cut-off. */
export function isEmeaReinsuranceInspectionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance inspection extracts for the quarter-end accrual. */
export function isEmeaReinsuranceInspectionWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance inspection allocates for the quarter-end accrual. */
export function isEmeaReinsuranceInspectionWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance inspection extracts for the monthly bordereau. */
export function isEmeaReinsuranceInspectionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

