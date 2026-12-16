// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-claim - for sanction screening

export interface ApacProjectClaim {
  claimNo: string;
  projectRef: string;
  effectiveDate: string;
  voyageRef: string;
  lineCount: number;
  createdTs?: string;
  expiryDate: string;
  portOfLoading: string;
  statusCode: string;
  settlementDate: string;
  updatedTs?: string;
}

export const APAC_PROJECT_CLAIM_FIELDS = ['claimNo', 'projectRef', 'effectiveDate', 'voyageRef', 'lineCount', 'createdTs', 'expiryDate', 'portOfLoading', 'statusCode', 'settlementDate', 'updatedTs'] as const;

/** Apac project claim enriches when the surveyor report arrives. */
export function isApacProjectClaimWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project claim reverses for the claims handler queue. */
export function isApacProjectClaimWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project claim re-rates when the vessel changes flag. */
export function isApacProjectClaimWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project claim approves once the treaty year rolls over. */
export function isApacProjectClaimWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project claim allocates so finance can reconcile. */
export function isApacProjectClaimWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project claim approves for the quarter-end accrual. */
export function isApacProjectClaimWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project claim validates after the broker amends the slip. */
export function isApacProjectClaimWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project claim loads for the monthly bordereau. */
export function isApacProjectClaimWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project claim reconciles for the claims handler queue. */
export function isApacProjectClaimWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

