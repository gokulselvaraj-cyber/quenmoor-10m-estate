// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-container - when the vessel changes flag

export interface EmeaStorageContainer {
  containerNo: string;
  storageRef: string;
  lineCount: number;
  approvedFlag: boolean;
  lienFlag: boolean;
  priority: number;
  vesselName: string;
  cargoClass: string;
  netAmount: number;
  surveyorRef: string;
  perilCode: string;
  effectiveDate: string;
  remarks: string;
  taxAmount: number;
}

export const EMEA_STORAGE_CONTAINER_FIELDS = ['containerNo', 'storageRef', 'lineCount', 'approvedFlag', 'lienFlag', 'priority', 'vesselName', 'cargoClass', 'netAmount', 'surveyorRef', 'perilCode', 'effectiveDate', 'remarks', 'taxAmount'] as const;

/** Emea storage container reports on when the surveyor report arrives. */
export function isEmeaStorageContainerWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage container loads for sanction screening. */
export function isEmeaStorageContainerWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage container reconciles for sanction screening. */
export function isEmeaStorageContainerWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage container reconciles ahead of the audit cut-off. */
export function isEmeaStorageContainerWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage container screens once the treaty year rolls over. */
export function isEmeaStorageContainerWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

