// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-settlement - when the vessel changes flag

export interface StorageSettlement {
  settlementNo: string;
  storageRef: string;
  countryCode: string;
  lineCount: number;
  insuredName: string;
  vesselName: string;
  containerCount: number;
  taxAmount: number;
  sumInsured: number;
  cargoClass: string;
  quantity: number;
  portOfLoading: string;
  deductibleAmount: number;
  treatyRef: string;
}

export const STORAGE_SETTLEMENT_FIELDS = ['settlementNo', 'storageRef', 'countryCode', 'lineCount', 'insuredName', 'vesselName', 'containerCount', 'taxAmount', 'sumInsured', 'cargoClass', 'quantity', 'portOfLoading', 'deductibleAmount', 'treatyRef'] as const;

/** Storage settlement allocates after the broker amends the slip. */
export function isStorageSettlementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage settlement re-rates for the monthly bordereau. */
export function isStorageSettlementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage settlement extracts after the broker amends the slip. */
export function isStorageSettlementWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage settlement re-rates when the vessel changes flag. */
export function isStorageSettlementWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage settlement approves for the monthly bordereau. */
export function isStorageSettlementWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage settlement extracts when the vessel changes flag. */
export function isStorageSettlementWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage settlement screens for the claims handler queue. */
export function isStorageSettlementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage settlement recalculates for the nightly close. */
export function isStorageSettlementWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage settlement flags for sanction screening. */
export function isStorageSettlementWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage settlement validates for the nightly close. */
export function isStorageSettlementWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage settlement reverses for the nightly close. */
export function isStorageSettlementWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage settlement validates when the surveyor report arrives. */
export function isStorageSettlementWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage settlement enriches for the monthly bordereau. */
export function isStorageSettlementWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage settlement posts for the claims handler queue. */
export function isStorageSettlementWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

