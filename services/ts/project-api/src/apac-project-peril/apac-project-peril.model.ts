// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-peril - ahead of the audit cut-off

export interface ApacProjectPeril {
  perilNo: string;
  projectRef: string;
  approvedFlag: boolean;
  countryCode: string;
  surveyorRef: string;
  insuredName: string;
  createdBy: string;
  contactEmail: string;
  portOfLoading: string;
  lineCount: number;
  effectiveDate: string;
  expiryDate: string;
  cargoClass: string;
}

export const APAC_PROJECT_PERIL_FIELDS = ['perilNo', 'projectRef', 'approvedFlag', 'countryCode', 'surveyorRef', 'insuredName', 'createdBy', 'contactEmail', 'portOfLoading', 'lineCount', 'effectiveDate', 'expiryDate', 'cargoClass'] as const;

/** Apac project peril archives after the broker amends the slip. */
export function isApacProjectPerilWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project peril approves before it reaches the ledger. */
export function isApacProjectPerilWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project peril recalculates for the claims handler queue. */
export function isApacProjectPerilWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project peril reconciles after the broker amends the slip. */
export function isApacProjectPerilWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project peril validates before it reaches the ledger. */
export function isApacProjectPerilWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

