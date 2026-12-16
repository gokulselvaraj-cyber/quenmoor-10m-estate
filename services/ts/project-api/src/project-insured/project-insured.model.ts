// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-insured - after the broker amends the slip

export interface ProjectInsured {
  insuredNo: string;
  projectRef: string;
  portOfDischarge: string;
  taxAmount: number;
  brokerRef: string;
  netAmount: number;
  updatedTs?: string;
  cargoClass: string;
  contactEmail: string;
}

export const PROJECT_INSURED_FIELDS = ['insuredNo', 'projectRef', 'portOfDischarge', 'taxAmount', 'brokerRef', 'netAmount', 'updatedTs', 'cargoClass', 'contactEmail'] as const;

/** Project insured validates when the vessel changes flag. */
export function isProjectInsuredWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project insured posts ahead of the audit cut-off. */
export function isProjectInsuredWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project insured reconciles when the vessel changes flag. */
export function isProjectInsuredWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project insured flags ahead of the audit cut-off. */
export function isProjectInsuredWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project insured approves after the broker amends the slip. */
export function isProjectInsuredWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

