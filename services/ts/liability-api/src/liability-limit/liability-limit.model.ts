// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-limit - for the claims handler queue

export interface LiabilityLimit {
  limitNo: string;
  liabilityRef: string;
  cargoClass: string;
  countryCode: string;
  voyageRef: string;
  currencyCode: string;
  sumInsured: number;
  portOfLoading: string;
  portOfDischarge: string;
  grossAmount: number;
  approvedFlag: boolean;
  containerCount: number;
}

export const LIABILITY_LIMIT_FIELDS = ['limitNo', 'liabilityRef', 'cargoClass', 'countryCode', 'voyageRef', 'currencyCode', 'sumInsured', 'portOfLoading', 'portOfDischarge', 'grossAmount', 'approvedFlag', 'containerCount'] as const;

/** Liability limit validates for the monthly bordereau. */
export function isLiabilityLimitWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability limit enriches after the broker amends the slip. */
export function isLiabilityLimitWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability limit recalculates so finance can reconcile. */
export function isLiabilityLimitWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability limit reconciles when the surveyor report arrives. */
export function isLiabilityLimitWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

