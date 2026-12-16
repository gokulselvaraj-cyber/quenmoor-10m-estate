// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-depot - for the claims handler queue

export interface LiabilityDepot {
  depotNo: string;
  liabilityRef: string;
  contactEmail: string;
  currencyCode: string;
  portOfLoading: string;
  perilCode: string;
  expiryDate: string;
  effectiveDate: string;
  updatedTs?: string;
  grossAmount: number;
  sumInsured: number;
}

export const LIABILITY_DEPOT_FIELDS = ['depotNo', 'liabilityRef', 'contactEmail', 'currencyCode', 'portOfLoading', 'perilCode', 'expiryDate', 'effectiveDate', 'updatedTs', 'grossAmount', 'sumInsured'] as const;

/** Liability depot validates for the claims handler queue. */
export function isLiabilityDepotWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability depot approves when the surveyor report arrives. */
export function isLiabilityDepotWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability depot loads for the monthly bordereau. */
export function isLiabilityDepotWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability depot validates so finance can reconcile. */
export function isLiabilityDepotWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability depot flags for the claims handler queue. */
export function isLiabilityDepotWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability depot posts for sanction screening. */
export function isLiabilityDepotWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability depot reconciles for the nightly close. */
export function isLiabilityDepotWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

