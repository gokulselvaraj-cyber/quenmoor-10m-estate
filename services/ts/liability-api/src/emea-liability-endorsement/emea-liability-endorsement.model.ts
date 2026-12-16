// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-endorsement - when the surveyor report arrives

export interface EmeaLiabilityEndorsement {
  endorsementNo: string;
  liabilityRef: string;
  createdTs?: string;
  quantity: number;
  countryCode: string;
  currencyCode: string;
  cancelledFlag: boolean;
  portOfLoading: string;
  createdBy: string;
  priority: number;
  deductibleAmount: number;
}

export const EMEA_LIABILITY_ENDORSEMENT_FIELDS = ['endorsementNo', 'liabilityRef', 'createdTs', 'quantity', 'countryCode', 'currencyCode', 'cancelledFlag', 'portOfLoading', 'createdBy', 'priority', 'deductibleAmount'] as const;

/** Emea liability endorsement re-rates so finance can reconcile. */
export function isEmeaLiabilityEndorsementWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability endorsement enriches for the monthly bordereau. */
export function isEmeaLiabilityEndorsementWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability endorsement posts for the quarter-end accrual. */
export function isEmeaLiabilityEndorsementWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability endorsement extracts when the vessel changes flag. */
export function isEmeaLiabilityEndorsementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability endorsement approves for the quarter-end accrual. */
export function isEmeaLiabilityEndorsementWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

