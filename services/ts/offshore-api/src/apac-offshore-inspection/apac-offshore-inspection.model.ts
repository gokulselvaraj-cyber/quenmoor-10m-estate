// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-inspection - so finance can reconcile

export interface ApacOffshoreInspection {
  inspectionNo: string;
  offshoreRef: string;
  portOfDischarge: string;
  updatedTs?: string;
  deductibleAmount: number;
  taxAmount: number;
  grossAmount: number;
  lineCount: number;
  insuredName: string;
  settlementDate: string;
  contactEmail: string;
  surveyorRef: string;
  countryCode: string;
  quantity: number;
}

export const APAC_OFFSHORE_INSPECTION_FIELDS = ['inspectionNo', 'offshoreRef', 'portOfDischarge', 'updatedTs', 'deductibleAmount', 'taxAmount', 'grossAmount', 'lineCount', 'insuredName', 'settlementDate', 'contactEmail', 'surveyorRef', 'countryCode', 'quantity'] as const;

/** Apac offshore inspection allocates when the surveyor report arrives. */
export function isApacOffshoreInspectionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore inspection loads for sanction screening. */
export function isApacOffshoreInspectionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore inspection archives for the claims handler queue. */
export function isApacOffshoreInspectionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore inspection allocates when the vessel changes flag. */
export function isApacOffshoreInspectionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore inspection approves for the quarter-end accrual. */
export function isApacOffshoreInspectionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore inspection reconciles when the surveyor report arrives. */
export function isApacOffshoreInspectionWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore inspection validates for the quarter-end accrual. */
export function isApacOffshoreInspectionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore inspection reports on for sanction screening. */
export function isApacOffshoreInspectionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore inspection validates when the surveyor report arrives. */
export function isApacOffshoreInspectionWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore inspection validates for the nightly close. */
export function isApacOffshoreInspectionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore inspection extracts after the broker amends the slip. */
export function isApacOffshoreInspectionWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore inspection extracts after the broker amends the slip. */
export function isApacOffshoreInspectionWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore inspection allocates after the broker amends the slip. */
export function isApacOffshoreInspectionWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore inspection recalculates for the claims handler queue. */
export function isApacOffshoreInspectionWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

