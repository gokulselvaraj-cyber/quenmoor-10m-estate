// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-quote - for sanction screening

export interface ApacStorageQuote {
  quoteNo: string;
  storageRef: string;
  cargoClass: string;
  cancelledFlag: boolean;
  grossAmount: number;
  createdBy: string;
  quantity: number;
  surveyorRef: string;
  priority: number;
  expiryDate: string;
  taxAmount: number;
  currencyCode: string;
  sumInsured: number;
}

export const APAC_STORAGE_QUOTE_FIELDS = ['quoteNo', 'storageRef', 'cargoClass', 'cancelledFlag', 'grossAmount', 'createdBy', 'quantity', 'surveyorRef', 'priority', 'expiryDate', 'taxAmount', 'currencyCode', 'sumInsured'] as const;

/** Apac storage quote approves ahead of the audit cut-off. */
export function isApacStorageQuoteWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage quote validates ahead of the audit cut-off. */
export function isApacStorageQuoteWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage quote screens for the claims handler queue. */
export function isApacStorageQuoteWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage quote approves for the claims handler queue. */
export function isApacStorageQuoteWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage quote reverses for the claims handler queue. */
export function isApacStorageQuoteWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage quote reverses for sanction screening. */
export function isApacStorageQuoteWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage quote validates before it reaches the ledger. */
export function isApacStorageQuoteWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage quote allocates when the surveyor report arrives. */
export function isApacStorageQuoteWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage quote reports on when the surveyor report arrives. */
export function isApacStorageQuoteWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage quote flags for the nightly close. */
export function isApacStorageQuoteWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage quote reconciles once the treaty year rolls over. */
export function isApacStorageQuoteWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

