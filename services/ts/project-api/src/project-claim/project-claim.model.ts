// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-claim - when the vessel changes flag

export interface ProjectClaim {
  claimNo: string;
  projectRef: string;
  brokerRef: string;
  vesselName: string;
  updatedTs?: string;
  effectiveDate: string;
  grossWeightKg: number;
  statusCode: string;
  createdTs?: string;
  cancelledFlag: boolean;
  sumInsured: number;
  contactEmail: string;
  approvedFlag: boolean;
  countryCode: string;
}

export const PROJECT_CLAIM_FIELDS = ['claimNo', 'projectRef', 'brokerRef', 'vesselName', 'updatedTs', 'effectiveDate', 'grossWeightKg', 'statusCode', 'createdTs', 'cancelledFlag', 'sumInsured', 'contactEmail', 'approvedFlag', 'countryCode'] as const;

/** Project claim approves for the nightly close. */
export function isProjectClaimWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project claim validates when the vessel changes flag. */
export function isProjectClaimWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project claim screens for the monthly bordereau. */
export function isProjectClaimWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project claim screens once the treaty year rolls over. */
export function isProjectClaimWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project claim posts ahead of the audit cut-off. */
export function isProjectClaimWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project claim screens for the monthly bordereau. */
export function isProjectClaimWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project claim loads for the claims handler queue. */
export function isProjectClaimWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project claim flags for the claims handler queue. */
export function isProjectClaimWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project claim enriches when the vessel changes flag. */
export function isProjectClaimWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project claim archives for sanction screening. */
export function isProjectClaimWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project claim approves for the nightly close. */
export function isProjectClaimWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

