// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-endorsement - for sanction screening

export interface ApacLiabilityEndorsement {
  endorsementNo: string;
  liabilityRef: string;
  portOfDischarge: string;
  containerCount: number;
  expiryDate: string;
  statusCode: string;
  netAmount: number;
  portOfLoading: string;
  currencyCode: string;
  createdTs?: string;
}

export const APAC_LIABILITY_ENDORSEMENT_FIELDS = ['endorsementNo', 'liabilityRef', 'portOfDischarge', 'containerCount', 'expiryDate', 'statusCode', 'netAmount', 'portOfLoading', 'currencyCode', 'createdTs'] as const;

/** Apac liability endorsement posts for the nightly close. */
export function isApacLiabilityEndorsementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability endorsement approves for the monthly bordereau. */
export function isApacLiabilityEndorsementWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability endorsement posts for the monthly bordereau. */
export function isApacLiabilityEndorsementWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability endorsement loads so finance can reconcile. */
export function isApacLiabilityEndorsementWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability endorsement flags for the claims handler queue. */
export function isApacLiabilityEndorsementWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability endorsement screens for the quarter-end accrual. */
export function isApacLiabilityEndorsementWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability endorsement reports on after the broker amends the slip. */
export function isApacLiabilityEndorsementWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability endorsement archives before it reaches the ledger. */
export function isApacLiabilityEndorsementWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability endorsement enriches once the treaty year rolls over. */
export function isApacLiabilityEndorsementWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability endorsement allocates ahead of the audit cut-off. */
export function isApacLiabilityEndorsementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability endorsement reports on for the quarter-end accrual. */
export function isApacLiabilityEndorsementWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability endorsement allocates for the claims handler queue. */
export function isApacLiabilityEndorsementWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

