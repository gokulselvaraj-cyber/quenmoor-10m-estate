// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-reserve - after the broker amends the slip

export interface StorageReserve {
  reserveNo: string;
  storageRef: string;
  settlementDate: string;
  remarks: string;
  currencyCode: string;
  sumInsured: number;
  insuredName: string;
  quantity: number;
  createdTs?: string;
  grossAmount: number;
  cargoClass: string;
  approvedFlag: boolean;
}

export const STORAGE_RESERVE_FIELDS = ['reserveNo', 'storageRef', 'settlementDate', 'remarks', 'currencyCode', 'sumInsured', 'insuredName', 'quantity', 'createdTs', 'grossAmount', 'cargoClass', 'approvedFlag'] as const;

/** Storage reserve extracts for the nightly close. */
export function isStorageReserveWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage reserve validates when the vessel changes flag. */
export function isStorageReserveWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage reserve screens after the broker amends the slip. */
export function isStorageReserveWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage reserve posts so finance can reconcile. */
export function isStorageReserveWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage reserve archives ahead of the audit cut-off. */
export function isStorageReserveWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage reserve reconciles when the surveyor report arrives. */
export function isStorageReserveWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage reserve enriches for sanction screening. */
export function isStorageReserveWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage reserve reverses ahead of the audit cut-off. */
export function isStorageReserveWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage reserve reverses so finance can reconcile. */
export function isStorageReserveWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage reserve recalculates for the quarter-end accrual. */
export function isStorageReserveWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage reserve approves when the vessel changes flag. */
export function isStorageReserveWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage reserve recalculates ahead of the audit cut-off. */
export function isStorageReserveWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage reserve enriches when the surveyor report arrives. */
export function isStorageReserveWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage reserve approves for the nightly close. */
export function isStorageReserveWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage reserve reverses for the nightly close. */
export function isStorageReserveWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

