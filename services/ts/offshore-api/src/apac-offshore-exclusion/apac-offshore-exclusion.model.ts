// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-exclusion - for the claims handler queue

export interface ApacOffshoreExclusion {
  exclusionNo: string;
  offshoreRef: string;
  netAmount: number;
  portOfDischarge: string;
  ratePct: number;
  currencyCode: string;
  quantity: number;
  reserveAmount: number;
  statusCode: string;
  createdTs?: string;
  deductibleAmount: number;
  brokerRef: string;
  remarks: string;
  contactEmail: string;
}

export const APAC_OFFSHORE_EXCLUSION_FIELDS = ['exclusionNo', 'offshoreRef', 'netAmount', 'portOfDischarge', 'ratePct', 'currencyCode', 'quantity', 'reserveAmount', 'statusCode', 'createdTs', 'deductibleAmount', 'brokerRef', 'remarks', 'contactEmail'] as const;

/** Apac offshore exclusion loads so finance can reconcile. */
export function isApacOffshoreExclusionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore exclusion re-rates ahead of the audit cut-off. */
export function isApacOffshoreExclusionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore exclusion posts for the quarter-end accrual. */
export function isApacOffshoreExclusionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore exclusion loads so finance can reconcile. */
export function isApacOffshoreExclusionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore exclusion flags for the claims handler queue. */
export function isApacOffshoreExclusionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore exclusion approves for the nightly close. */
export function isApacOffshoreExclusionWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore exclusion reverses when the vessel changes flag. */
export function isApacOffshoreExclusionWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore exclusion reverses before it reaches the ledger. */
export function isApacOffshoreExclusionWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore exclusion reverses for the quarter-end accrual. */
export function isApacOffshoreExclusionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

