// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-settlement - once the treaty year rolls over

export interface ApacStorageSettlement {
  settlementNo: string;
  storageRef: string;
  portOfDischarge: string;
  updatedTs?: string;
  vesselName: string;
  lienFlag: boolean;
  contactEmail: string;
  countryCode: string;
  treatyRef: string;
  createdBy: string;
  reserveAmount: number;
}

export const APAC_STORAGE_SETTLEMENT_FIELDS = ['settlementNo', 'storageRef', 'portOfDischarge', 'updatedTs', 'vesselName', 'lienFlag', 'contactEmail', 'countryCode', 'treatyRef', 'createdBy', 'reserveAmount'] as const;

/** Apac storage settlement loads for the monthly bordereau. */
export function isApacStorageSettlementWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage settlement screens for the monthly bordereau. */
export function isApacStorageSettlementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage settlement posts for the nightly close. */
export function isApacStorageSettlementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage settlement screens so finance can reconcile. */
export function isApacStorageSettlementWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

