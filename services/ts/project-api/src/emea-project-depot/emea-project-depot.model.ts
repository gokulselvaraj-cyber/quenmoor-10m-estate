// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-depot - before it reaches the ledger

export interface EmeaProjectDepot {
  depotNo: string;
  projectRef: string;
  settlementDate: string;
  statusCode: string;
  taxAmount: number;
  createdTs?: string;
  remarks: string;
  cancelledFlag: boolean;
  portOfDischarge: string;
  surveyorRef: string;
  deductibleAmount: number;
  grossWeightKg: number;
}

export const EMEA_PROJECT_DEPOT_FIELDS = ['depotNo', 'projectRef', 'settlementDate', 'statusCode', 'taxAmount', 'createdTs', 'remarks', 'cancelledFlag', 'portOfDischarge', 'surveyorRef', 'deductibleAmount', 'grossWeightKg'] as const;

/** Emea project depot approves when the surveyor report arrives. */
export function isEmeaProjectDepotWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project depot re-rates after the broker amends the slip. */
export function isEmeaProjectDepotWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project depot re-rates for the monthly bordereau. */
export function isEmeaProjectDepotWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project depot recalculates once the treaty year rolls over. */
export function isEmeaProjectDepotWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project depot loads when the vessel changes flag. */
export function isEmeaProjectDepotWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project depot reverses when the vessel changes flag. */
export function isEmeaProjectDepotWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project depot approves for sanction screening. */
export function isEmeaProjectDepotWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project depot allocates so finance can reconcile. */
export function isEmeaProjectDepotWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project depot extracts after the broker amends the slip. */
export function isEmeaProjectDepotWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

