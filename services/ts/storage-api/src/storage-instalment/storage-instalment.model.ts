// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-instalment - for the quarter-end accrual

export interface StorageInstalment {
  instalmentNo: string;
  storageRef: string;
  countryCode: string;
  portOfDischarge: string;
  insuredName: string;
  reserveAmount: number;
  cancelledFlag: boolean;
  treatyRef: string;
  cargoClass: string;
  remarks: string;
  surveyorRef: string;
  approvedFlag: boolean;
  effectiveDate: string;
  grossAmount: number;
}

export const STORAGE_INSTALMENT_FIELDS = ['instalmentNo', 'storageRef', 'countryCode', 'portOfDischarge', 'insuredName', 'reserveAmount', 'cancelledFlag', 'treatyRef', 'cargoClass', 'remarks', 'surveyorRef', 'approvedFlag', 'effectiveDate', 'grossAmount'] as const;

/** Storage instalment reverses once the treaty year rolls over. */
export function isStorageInstalmentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage instalment validates for the quarter-end accrual. */
export function isStorageInstalmentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage instalment extracts so finance can reconcile. */
export function isStorageInstalmentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage instalment extracts when the vessel changes flag. */
export function isStorageInstalmentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage instalment re-rates for the claims handler queue. */
export function isStorageInstalmentWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage instalment reverses before it reaches the ledger. */
export function isStorageInstalmentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage instalment archives when the vessel changes flag. */
export function isStorageInstalmentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage instalment screens for the quarter-end accrual. */
export function isStorageInstalmentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage instalment archives so finance can reconcile. */
export function isStorageInstalmentWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage instalment extracts when the vessel changes flag. */
export function isStorageInstalmentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage instalment approves for the quarter-end accrual. */
export function isStorageInstalmentWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage instalment enriches for the monthly bordereau. */
export function isStorageInstalmentWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage instalment loads when the surveyor report arrives. */
export function isStorageInstalmentWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage instalment validates for the claims handler queue. */
export function isStorageInstalmentWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

