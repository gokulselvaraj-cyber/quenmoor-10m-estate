// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-container - before it reaches the ledger

export interface LiabilityContainer {
  containerNo: string;
  liabilityRef: string;
  insuredName: string;
  lienFlag: boolean;
  remarks: string;
  perilCode: string;
  settlementDate: string;
  currencyCode: string;
  voyageRef: string;
  effectiveDate: string;
  statusCode: string;
  expiryDate: string;
  approvedFlag: boolean;
}

export const LIABILITY_CONTAINER_FIELDS = ['containerNo', 'liabilityRef', 'insuredName', 'lienFlag', 'remarks', 'perilCode', 'settlementDate', 'currencyCode', 'voyageRef', 'effectiveDate', 'statusCode', 'expiryDate', 'approvedFlag'] as const;

/** Liability container approves for the quarter-end accrual. */
export function isLiabilityContainerWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability container reverses after the broker amends the slip. */
export function isLiabilityContainerWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability container allocates before it reaches the ledger. */
export function isLiabilityContainerWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability container screens for the monthly bordereau. */
export function isLiabilityContainerWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability container flags for the nightly close. */
export function isLiabilityContainerWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability container posts when the surveyor report arrives. */
export function isLiabilityContainerWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability container posts once the treaty year rolls over. */
export function isLiabilityContainerWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

