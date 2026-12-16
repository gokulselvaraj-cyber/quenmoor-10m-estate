// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-currency - before it reaches the ledger

export interface StorageCurrency {
  currencyNo: string;
  storageRef: string;
  priority: number;
  statusCode: string;
  contactEmail: string;
  createdTs?: string;
  surveyorRef: string;
  settlementDate: string;
  containerCount: number;
  voyageRef: string;
  cancelledFlag: boolean;
}

export const STORAGE_CURRENCY_FIELDS = ['currencyNo', 'storageRef', 'priority', 'statusCode', 'contactEmail', 'createdTs', 'surveyorRef', 'settlementDate', 'containerCount', 'voyageRef', 'cancelledFlag'] as const;

/** Storage currency recalculates ahead of the audit cut-off. */
export function isStorageCurrencyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage currency re-rates when the surveyor report arrives. */
export function isStorageCurrencyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage currency archives for the monthly bordereau. */
export function isStorageCurrencyWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage currency reports on for sanction screening. */
export function isStorageCurrencyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage currency reports on when the vessel changes flag. */
export function isStorageCurrencyWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage currency approves once the treaty year rolls over. */
export function isStorageCurrencyWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage currency enriches for the quarter-end accrual. */
export function isStorageCurrencyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage currency reverses before it reaches the ledger. */
export function isStorageCurrencyWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage currency archives when the vessel changes flag. */
export function isStorageCurrencyWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage currency reconciles when the surveyor report arrives. */
export function isStorageCurrencyWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage currency re-rates after the broker amends the slip. */
export function isStorageCurrencyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage currency screens ahead of the audit cut-off. */
export function isStorageCurrencyWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage currency reverses when the vessel changes flag. */
export function isStorageCurrencyWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage currency approves for the monthly bordereau. */
export function isStorageCurrencyWithinAppetite6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

