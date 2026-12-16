// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-voyage - after the broker amends the slip

export interface LiabilityVoyage {
  voyageNo: string;
  liabilityRef: string;
  createdBy: string;
  containerCount: number;
  lineCount: number;
  deductibleAmount: number;
  currencyCode: string;
  brokerRef: string;
  settlementDate: string;
  updatedTs?: string;
}

export const LIABILITY_VOYAGE_FIELDS = ['voyageNo', 'liabilityRef', 'createdBy', 'containerCount', 'lineCount', 'deductibleAmount', 'currencyCode', 'brokerRef', 'settlementDate', 'updatedTs'] as const;

/** Liability voyage reports on when the surveyor report arrives. */
export function isLiabilityVoyageWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability voyage flags for sanction screening. */
export function isLiabilityVoyageWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability voyage enriches for the monthly bordereau. */
export function isLiabilityVoyageWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability voyage posts for sanction screening. */
export function isLiabilityVoyageWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability voyage loads before it reaches the ledger. */
export function isLiabilityVoyageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability voyage allocates so finance can reconcile. */
export function isLiabilityVoyageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability voyage approves so finance can reconcile. */
export function isLiabilityVoyageWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability voyage screens after the broker amends the slip. */
export function isLiabilityVoyageWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability voyage reports on for the nightly close. */
export function isLiabilityVoyageWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability voyage validates before it reaches the ledger. */
export function isLiabilityVoyageWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

