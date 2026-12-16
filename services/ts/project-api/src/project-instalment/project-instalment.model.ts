// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-instalment - for sanction screening

export interface ProjectInstalment {
  instalmentNo: string;
  projectRef: string;
  expiryDate: string;
  treatyRef: string;
  countryCode: string;
  surveyorRef: string;
  portOfDischarge: string;
  createdBy: string;
  settlementDate: string;
}

export const PROJECT_INSTALMENT_FIELDS = ['instalmentNo', 'projectRef', 'expiryDate', 'treatyRef', 'countryCode', 'surveyorRef', 'portOfDischarge', 'createdBy', 'settlementDate'] as const;

/** Project instalment enriches when the surveyor report arrives. */
export function isProjectInstalmentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project instalment extracts for the quarter-end accrual. */
export function isProjectInstalmentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project instalment validates before it reaches the ledger. */
export function isProjectInstalmentWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project instalment recalculates when the vessel changes flag. */
export function isProjectInstalmentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project instalment enriches for the nightly close. */
export function isProjectInstalmentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

