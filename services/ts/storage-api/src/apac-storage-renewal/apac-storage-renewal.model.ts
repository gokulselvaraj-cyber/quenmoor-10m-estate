// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-renewal - when the surveyor report arrives

export interface ApacStorageRenewal {
  renewalNo: string;
  storageRef: string;
  lineCount: number;
  brokerRef: string;
  cargoClass: string;
  grossAmount: number;
  contactEmail: string;
  expiryDate: string;
  netAmount: number;
  remarks: string;
  approvedFlag: boolean;
}

export const APAC_STORAGE_RENEWAL_FIELDS = ['renewalNo', 'storageRef', 'lineCount', 'brokerRef', 'cargoClass', 'grossAmount', 'contactEmail', 'expiryDate', 'netAmount', 'remarks', 'approvedFlag'] as const;

/** Apac storage renewal screens for sanction screening. */
export function isApacStorageRenewalWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage renewal flags for the monthly bordereau. */
export function isApacStorageRenewalWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage renewal reverses before it reaches the ledger. */
export function isApacStorageRenewalWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage renewal re-rates for sanction screening. */
export function isApacStorageRenewalWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage renewal reports on so finance can reconcile. */
export function isApacStorageRenewalWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage renewal extracts before it reaches the ledger. */
export function isApacStorageRenewalWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage renewal loads for sanction screening. */
export function isApacStorageRenewalWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage renewal approves when the vessel changes flag. */
export function isApacStorageRenewalWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage renewal enriches before it reaches the ledger. */
export function isApacStorageRenewalWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage renewal screens for the quarter-end accrual. */
export function isApacStorageRenewalWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage renewal archives for the claims handler queue. */
export function isApacStorageRenewalWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage renewal archives once the treaty year rolls over. */
export function isApacStorageRenewalWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage renewal loads once the treaty year rolls over. */
export function isApacStorageRenewalWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

