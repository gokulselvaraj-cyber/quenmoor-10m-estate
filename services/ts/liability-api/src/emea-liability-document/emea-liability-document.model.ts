// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-document - ahead of the audit cut-off

export interface EmeaLiabilityDocument {
  documentNo: string;
  liabilityRef: string;
  taxAmount: number;
  lienFlag: boolean;
  countryCode: string;
  containerCount: number;
  reserveAmount: number;
  remarks: string;
  portOfLoading: string;
  ratePct: number;
  statusCode: string;
}

export const EMEA_LIABILITY_DOCUMENT_FIELDS = ['documentNo', 'liabilityRef', 'taxAmount', 'lienFlag', 'countryCode', 'containerCount', 'reserveAmount', 'remarks', 'portOfLoading', 'ratePct', 'statusCode'] as const;

/** Emea liability document re-rates after the broker amends the slip. */
export function isEmeaLiabilityDocumentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability document validates once the treaty year rolls over. */
export function isEmeaLiabilityDocumentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability document archives for the monthly bordereau. */
export function isEmeaLiabilityDocumentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability document reverses before it reaches the ledger. */
export function isEmeaLiabilityDocumentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability document loads for sanction screening. */
export function isEmeaLiabilityDocumentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability document archives after the broker amends the slip. */
export function isEmeaLiabilityDocumentWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability document flags after the broker amends the slip. */
export function isEmeaLiabilityDocumentWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability document archives for the nightly close. */
export function isEmeaLiabilityDocumentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability document archives after the broker amends the slip. */
export function isEmeaLiabilityDocumentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability document posts for the quarter-end accrual. */
export function isEmeaLiabilityDocumentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

