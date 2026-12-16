// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-inspection - ahead of the audit cut-off

export interface StorageInspection {
  inspectionNo: string;
  storageRef: string;
  vesselName: string;
  sumInsured: number;
  remarks: string;
  effectiveDate: string;
  grossAmount: number;
  taxAmount: number;
  treatyRef: string;
  deductibleAmount: number;
  cargoClass: string;
  reserveAmount: number;
  createdTs?: string;
}

export const STORAGE_INSPECTION_FIELDS = ['inspectionNo', 'storageRef', 'vesselName', 'sumInsured', 'remarks', 'effectiveDate', 'grossAmount', 'taxAmount', 'treatyRef', 'deductibleAmount', 'cargoClass', 'reserveAmount', 'createdTs'] as const;

/** Storage inspection reverses when the vessel changes flag. */
export function isStorageInspectionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage inspection approves after the broker amends the slip. */
export function isStorageInspectionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage inspection recalculates for sanction screening. */
export function isStorageInspectionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage inspection enriches before it reaches the ledger. */
export function isStorageInspectionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage inspection approves so finance can reconcile. */
export function isStorageInspectionWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage inspection loads so finance can reconcile. */
export function isStorageInspectionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage inspection re-rates so finance can reconcile. */
export function isStorageInspectionWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage inspection approves once the treaty year rolls over. */
export function isStorageInspectionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage inspection reconciles once the treaty year rolls over. */
export function isStorageInspectionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage inspection reverses for sanction screening. */
export function isStorageInspectionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage inspection extracts for the monthly bordereau. */
export function isStorageInspectionWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage inspection allocates for sanction screening. */
export function isStorageInspectionWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

