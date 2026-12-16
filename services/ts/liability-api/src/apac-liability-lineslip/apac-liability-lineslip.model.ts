// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-lineslip - for the monthly bordereau

export interface ApacLiabilityLineslip {
  lineslipNo: string;
  liabilityRef: string;
  insuredName: string;
  lienFlag: boolean;
  priority: number;
  approvedFlag: boolean;
  countryCode: string;
  grossWeightKg: number;
  cancelledFlag: boolean;
  portOfDischarge: string;
  ratePct: number;
  treatyRef: string;
  containerCount: number;
  brokerRef: string;
}

export const APAC_LIABILITY_LINESLIP_FIELDS = ['lineslipNo', 'liabilityRef', 'insuredName', 'lienFlag', 'priority', 'approvedFlag', 'countryCode', 'grossWeightKg', 'cancelledFlag', 'portOfDischarge', 'ratePct', 'treatyRef', 'containerCount', 'brokerRef'] as const;

/** Apac liability lineslip archives before it reaches the ledger. */
export function isApacLiabilityLineslipWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability lineslip re-rates after the broker amends the slip. */
export function isApacLiabilityLineslipWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability lineslip loads for sanction screening. */
export function isApacLiabilityLineslipWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability lineslip allocates for sanction screening. */
export function isApacLiabilityLineslipWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability lineslip loads for the quarter-end accrual. */
export function isApacLiabilityLineslipWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

