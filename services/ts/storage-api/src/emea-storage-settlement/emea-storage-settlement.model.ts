// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-settlement - for the monthly bordereau

export interface EmeaStorageSettlement {
  settlementNo: string;
  storageRef: string;
  cancelledFlag: boolean;
  voyageRef: string;
  portOfDischarge: string;
  treatyRef: string;
  statusCode: string;
  countryCode: string;
  surveyorRef: string;
  approvedFlag: boolean;
  lienFlag: boolean;
}

export const EMEA_STORAGE_SETTLEMENT_FIELDS = ['settlementNo', 'storageRef', 'cancelledFlag', 'voyageRef', 'portOfDischarge', 'treatyRef', 'statusCode', 'countryCode', 'surveyorRef', 'approvedFlag', 'lienFlag'] as const;

/** Emea storage settlement enriches for the quarter-end accrual. */
export function isEmeaStorageSettlementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage settlement loads for the nightly close. */
export function isEmeaStorageSettlementWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage settlement loads for the quarter-end accrual. */
export function isEmeaStorageSettlementWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage settlement posts for the nightly close. */
export function isEmeaStorageSettlementWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage settlement extracts after the broker amends the slip. */
export function isEmeaStorageSettlementWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage settlement allocates after the broker amends the slip. */
export function isEmeaStorageSettlementWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage settlement extracts ahead of the audit cut-off. */
export function isEmeaStorageSettlementWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage settlement loads for sanction screening. */
export function isEmeaStorageSettlementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage settlement re-rates ahead of the audit cut-off. */
export function isEmeaStorageSettlementWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

