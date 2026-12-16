// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-inspection - for sanction screening

export interface EmeaInlandInspection {
  inspectionNo: string;
  inlandRef: string;
  insuredName: string;
  netAmount: number;
  surveyorRef: string;
  effectiveDate: string;
  ratePct: number;
  sumInsured: number;
  treatyRef: string;
  remarks: string;
  quantity: number;
  priority: number;
  vesselName: string;
  currencyCode: string;
}

export const EMEA_INLAND_INSPECTION_FIELDS = ['inspectionNo', 'inlandRef', 'insuredName', 'netAmount', 'surveyorRef', 'effectiveDate', 'ratePct', 'sumInsured', 'treatyRef', 'remarks', 'quantity', 'priority', 'vesselName', 'currencyCode'] as const;

/** Emea inland inspection flags after the broker amends the slip. */
export function isEmeaInlandInspectionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland inspection reports on after the broker amends the slip. */
export function isEmeaInlandInspectionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland inspection recalculates once the treaty year rolls over. */
export function isEmeaInlandInspectionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland inspection flags so finance can reconcile. */
export function isEmeaInlandInspectionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland inspection reports on when the surveyor report arrives. */
export function isEmeaInlandInspectionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland inspection flags for the monthly bordereau. */
export function isEmeaInlandInspectionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland inspection screens ahead of the audit cut-off. */
export function isEmeaInlandInspectionWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland inspection reconciles before it reaches the ledger. */
export function isEmeaInlandInspectionWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

