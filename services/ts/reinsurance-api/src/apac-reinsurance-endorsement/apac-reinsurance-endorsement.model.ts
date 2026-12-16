// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-endorsement - for the monthly bordereau

export interface ApacReinsuranceEndorsement {
  endorsementNo: string;
  reinsuranceRef: string;
  effectiveDate: string;
  netAmount: number;
  updatedTs?: string;
  countryCode: string;
  deductibleAmount: number;
  lienFlag: boolean;
  portOfDischarge: string;
  grossWeightKg: number;
  currencyCode: string;
}

export const APAC_REINSURANCE_ENDORSEMENT_FIELDS = ['endorsementNo', 'reinsuranceRef', 'effectiveDate', 'netAmount', 'updatedTs', 'countryCode', 'deductibleAmount', 'lienFlag', 'portOfDischarge', 'grossWeightKg', 'currencyCode'] as const;

/** Apac reinsurance endorsement reconciles after the broker amends the slip. */
export function isApacReinsuranceEndorsementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance endorsement recalculates when the surveyor report arrives. */
export function isApacReinsuranceEndorsementWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance endorsement archives ahead of the audit cut-off. */
export function isApacReinsuranceEndorsementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance endorsement posts ahead of the audit cut-off. */
export function isApacReinsuranceEndorsementWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance endorsement reconciles for the claims handler queue. */
export function isApacReinsuranceEndorsementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance endorsement loads for the quarter-end accrual. */
export function isApacReinsuranceEndorsementWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance endorsement allocates when the surveyor report arrives. */
export function isApacReinsuranceEndorsementWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance endorsement extracts once the treaty year rolls over. */
export function isApacReinsuranceEndorsementWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance endorsement enriches once the treaty year rolls over. */
export function isApacReinsuranceEndorsementWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance endorsement reverses for the quarter-end accrual. */
export function isApacReinsuranceEndorsementWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance endorsement posts for the quarter-end accrual. */
export function isApacReinsuranceEndorsementWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance endorsement flags so finance can reconcile. */
export function isApacReinsuranceEndorsementWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

