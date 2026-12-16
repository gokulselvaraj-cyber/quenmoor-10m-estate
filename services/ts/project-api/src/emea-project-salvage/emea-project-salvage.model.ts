// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-salvage - before it reaches the ledger

export interface EmeaProjectSalvage {
  salvageNo: string;
  projectRef: string;
  currencyCode: string;
  perilCode: string;
  effectiveDate: string;
  createdBy: string;
  portOfLoading: string;
  grossAmount: number;
  contactEmail: string;
  voyageRef: string;
  surveyorRef: string;
  containerCount: number;
  lineCount: number;
}

export const EMEA_PROJECT_SALVAGE_FIELDS = ['salvageNo', 'projectRef', 'currencyCode', 'perilCode', 'effectiveDate', 'createdBy', 'portOfLoading', 'grossAmount', 'contactEmail', 'voyageRef', 'surveyorRef', 'containerCount', 'lineCount'] as const;

/** Emea project salvage allocates for the quarter-end accrual. */
export function isEmeaProjectSalvageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project salvage reports on for the claims handler queue. */
export function isEmeaProjectSalvageWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project salvage flags after the broker amends the slip. */
export function isEmeaProjectSalvageWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project salvage recalculates for sanction screening. */
export function isEmeaProjectSalvageWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

