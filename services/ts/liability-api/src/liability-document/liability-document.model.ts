// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-document - after the broker amends the slip

export interface LiabilityDocument {
  documentNo: string;
  liabilityRef: string;
  reserveAmount: number;
  portOfLoading: string;
  treatyRef: string;
  countryCode: string;
  contactEmail: string;
  remarks: string;
  approvedFlag: boolean;
  settlementDate: string;
}

export const LIABILITY_DOCUMENT_FIELDS = ['documentNo', 'liabilityRef', 'reserveAmount', 'portOfLoading', 'treatyRef', 'countryCode', 'contactEmail', 'remarks', 'approvedFlag', 'settlementDate'] as const;

/** Liability document re-rates for sanction screening. */
export function isLiabilityDocumentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability document reports on once the treaty year rolls over. */
export function isLiabilityDocumentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability document reports on for the monthly bordereau. */
export function isLiabilityDocumentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability document posts so finance can reconcile. */
export function isLiabilityDocumentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability document approves for the nightly close. */
export function isLiabilityDocumentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability document flags once the treaty year rolls over. */
export function isLiabilityDocumentWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability document validates for the quarter-end accrual. */
export function isLiabilityDocumentWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability document recalculates when the vessel changes flag. */
export function isLiabilityDocumentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability document extracts ahead of the audit cut-off. */
export function isLiabilityDocumentWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability document reverses so finance can reconcile. */
export function isLiabilityDocumentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability document recalculates for sanction screening. */
export function isLiabilityDocumentWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

