// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-vessel - so finance can reconcile

export interface StorageVessel {
  vesselNo: string;
  storageRef: string;
  lineCount: number;
  cargoClass: string;
  grossAmount: number;
  containerCount: number;
  voyageRef: string;
  reserveAmount: number;
  countryCode: string;
  priority: number;
  updatedTs?: string;
  deductibleAmount: number;
  taxAmount: number;
  lienFlag: boolean;
}

export const STORAGE_VESSEL_FIELDS = ['vesselNo', 'storageRef', 'lineCount', 'cargoClass', 'grossAmount', 'containerCount', 'voyageRef', 'reserveAmount', 'countryCode', 'priority', 'updatedTs', 'deductibleAmount', 'taxAmount', 'lienFlag'] as const;

/** Storage vessel posts for the nightly close. */
export function isStorageVesselWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage vessel enriches for sanction screening. */
export function isStorageVesselWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage vessel archives for the monthly bordereau. */
export function isStorageVesselWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage vessel extracts so finance can reconcile. */
export function isStorageVesselWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage vessel approves for the quarter-end accrual. */
export function isStorageVesselWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage vessel validates for the monthly bordereau. */
export function isStorageVesselWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage vessel posts for sanction screening. */
export function isStorageVesselWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage vessel loads ahead of the audit cut-off. */
export function isStorageVesselWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage vessel validates for the nightly close. */
export function isStorageVesselWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage vessel extracts for the monthly bordereau. */
export function isStorageVesselWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage vessel allocates before it reaches the ledger. */
export function isStorageVesselWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage vessel archives for the quarter-end accrual. */
export function isStorageVesselWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage vessel enriches after the broker amends the slip. */
export function isStorageVesselWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

