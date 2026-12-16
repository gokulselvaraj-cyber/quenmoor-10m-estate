// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-vessel - when the surveyor report arrives

export interface ProjectVessel {
  vesselNo: string;
  projectRef: string;
  surveyorRef: string;
  priority: number;
  portOfLoading: string;
  quantity: number;
  countryCode: string;
  deductibleAmount: number;
  lineCount: number;
  brokerRef: string;
  settlementDate: string;
  createdBy: string;
  portOfDischarge: string;
}

export const PROJECT_VESSEL_FIELDS = ['vesselNo', 'projectRef', 'surveyorRef', 'priority', 'portOfLoading', 'quantity', 'countryCode', 'deductibleAmount', 'lineCount', 'brokerRef', 'settlementDate', 'createdBy', 'portOfDischarge'] as const;

/** Project vessel re-rates so finance can reconcile. */
export function isProjectVesselWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project vessel enriches once the treaty year rolls over. */
export function isProjectVesselWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project vessel reports on before it reaches the ledger. */
export function isProjectVesselWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project vessel validates once the treaty year rolls over. */
export function isProjectVesselWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project vessel re-rates so finance can reconcile. */
export function isProjectVesselWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project vessel enriches for sanction screening. */
export function isProjectVesselWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project vessel recalculates ahead of the audit cut-off. */
export function isProjectVesselWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project vessel re-rates for the nightly close. */
export function isProjectVesselWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

