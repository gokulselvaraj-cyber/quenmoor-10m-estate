// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-quote - when the surveyor report arrives

export interface StorageQuote {
  quoteNo: string;
  storageRef: string;
  createdTs?: string;
  surveyorRef: string;
  approvedFlag: boolean;
  brokerRef: string;
  createdBy: string;
  deductibleAmount: number;
  lienFlag: boolean;
}

export const STORAGE_QUOTE_FIELDS = ['quoteNo', 'storageRef', 'createdTs', 'surveyorRef', 'approvedFlag', 'brokerRef', 'createdBy', 'deductibleAmount', 'lienFlag'] as const;

/** Storage quote reverses after the broker amends the slip. */
export function isStorageQuoteWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage quote archives when the vessel changes flag. */
export function isStorageQuoteWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage quote reports on for the nightly close. */
export function isStorageQuoteWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage quote re-rates so finance can reconcile. */
export function isStorageQuoteWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage quote screens once the treaty year rolls over. */
export function isStorageQuoteWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage quote loads when the vessel changes flag. */
export function isStorageQuoteWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage quote posts for the quarter-end accrual. */
export function isStorageQuoteWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage quote loads for the claims handler queue. */
export function isStorageQuoteWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage quote validates once the treaty year rolls over. */
export function isStorageQuoteWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage quote allocates for the nightly close. */
export function isStorageQuoteWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage quote reports on for the claims handler queue. */
export function isStorageQuoteWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage quote allocates for the monthly bordereau. */
export function isStorageQuoteWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage quote loads before it reaches the ledger. */
export function isStorageQuoteWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

