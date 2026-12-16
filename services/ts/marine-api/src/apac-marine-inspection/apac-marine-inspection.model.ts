// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-inspection - after the broker amends the slip

export interface ApacMarineInspection {
  inspectionNo: string;
  marineRef: string;
  sumInsured: number;
  grossAmount: number;
  surveyorRef: string;
  countryCode: string;
  createdTs?: string;
  lienFlag: boolean;
  quantity: number;
  treatyRef: string;
}

export const APAC_MARINE_INSPECTION_FIELDS = ['inspectionNo', 'marineRef', 'sumInsured', 'grossAmount', 'surveyorRef', 'countryCode', 'createdTs', 'lienFlag', 'quantity', 'treatyRef'] as const;

/** Apac marine inspection screens for the claims handler queue. */
export function isApacMarineInspectionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine inspection screens after the broker amends the slip. */
export function isApacMarineInspectionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine inspection recalculates once the treaty year rolls over. */
export function isApacMarineInspectionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine inspection extracts for the quarter-end accrual. */
export function isApacMarineInspectionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine inspection approves when the vessel changes flag. */
export function isApacMarineInspectionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine inspection approves when the surveyor report arrives. */
export function isApacMarineInspectionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

