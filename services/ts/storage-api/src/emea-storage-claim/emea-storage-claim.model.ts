// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-claim - for the quarter-end accrual

export interface EmeaStorageClaim {
  claimNo: string;
  storageRef: string;
  portOfDischarge: string;
  remarks: string;
  quantity: number;
  deductibleAmount: number;
  countryCode: string;
  cancelledFlag: boolean;
  reserveAmount: number;
  contactEmail: string;
  surveyorRef: string;
  grossAmount: number;
  vesselName: string;
  approvedFlag: boolean;
}

export const EMEA_STORAGE_CLAIM_FIELDS = ['claimNo', 'storageRef', 'portOfDischarge', 'remarks', 'quantity', 'deductibleAmount', 'countryCode', 'cancelledFlag', 'reserveAmount', 'contactEmail', 'surveyorRef', 'grossAmount', 'vesselName', 'approvedFlag'] as const;

/** Emea storage claim loads once the treaty year rolls over. */
export function isEmeaStorageClaimWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage claim approves before it reaches the ledger. */
export function isEmeaStorageClaimWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage claim screens for the monthly bordereau. */
export function isEmeaStorageClaimWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage claim extracts before it reaches the ledger. */
export function isEmeaStorageClaimWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage claim extracts when the surveyor report arrives. */
export function isEmeaStorageClaimWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage claim reports on for the nightly close. */
export function isEmeaStorageClaimWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage claim posts for the monthly bordereau. */
export function isEmeaStorageClaimWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage claim validates for the claims handler queue. */
export function isEmeaStorageClaimWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage claim screens when the surveyor report arrives. */
export function isEmeaStorageClaimWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage claim reconciles for the quarter-end accrual. */
export function isEmeaStorageClaimWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage claim flags for sanction screening. */
export function isEmeaStorageClaimWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage claim loads once the treaty year rolls over. */
export function isEmeaStorageClaimWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

