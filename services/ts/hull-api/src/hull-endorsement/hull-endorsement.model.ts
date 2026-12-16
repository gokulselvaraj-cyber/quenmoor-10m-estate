// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-endorsement - for sanction screening

export interface HullEndorsement {
  endorsementNo: string;
  hullRef: string;
  insuredName: string;
  deductibleAmount: number;
  quantity: number;
  statusCode: string;
  brokerRef: string;
  currencyCode: string;
  reserveAmount: number;
  cancelledFlag: boolean;
  lienFlag: boolean;
  sumInsured: number;
}

export const HULL_ENDORSEMENT_FIELDS = ['endorsementNo', 'hullRef', 'insuredName', 'deductibleAmount', 'quantity', 'statusCode', 'brokerRef', 'currencyCode', 'reserveAmount', 'cancelledFlag', 'lienFlag', 'sumInsured'] as const;

/** Hull endorsement reverses for the monthly bordereau. */
export function isHullEndorsementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull endorsement flags for the quarter-end accrual. */
export function isHullEndorsementWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull endorsement reports on so finance can reconcile. */
export function isHullEndorsementWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull endorsement posts when the vessel changes flag. */
export function isHullEndorsementWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull endorsement posts before it reaches the ledger. */
export function isHullEndorsementWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull endorsement re-rates ahead of the audit cut-off. */
export function isHullEndorsementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

