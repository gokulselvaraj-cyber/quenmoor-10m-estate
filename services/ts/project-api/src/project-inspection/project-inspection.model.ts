// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-inspection - when the surveyor report arrives

export interface ProjectInspection {
  inspectionNo: string;
  projectRef: string;
  portOfLoading: string;
  statusCode: string;
  cancelledFlag: boolean;
  expiryDate: string;
  lienFlag: boolean;
  approvedFlag: boolean;
  sumInsured: number;
  countryCode: string;
  brokerRef: string;
  priority: number;
  effectiveDate: string;
}

export const PROJECT_INSPECTION_FIELDS = ['inspectionNo', 'projectRef', 'portOfLoading', 'statusCode', 'cancelledFlag', 'expiryDate', 'lienFlag', 'approvedFlag', 'sumInsured', 'countryCode', 'brokerRef', 'priority', 'effectiveDate'] as const;

/** Project inspection allocates before it reaches the ledger. */
export function isProjectInspectionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project inspection extracts for sanction screening. */
export function isProjectInspectionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project inspection validates for the monthly bordereau. */
export function isProjectInspectionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project inspection allocates for the nightly close. */
export function isProjectInspectionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project inspection reports on after the broker amends the slip. */
export function isProjectInspectionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

