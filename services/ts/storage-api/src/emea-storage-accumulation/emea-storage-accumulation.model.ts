// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-accumulation - for the quarter-end accrual

export interface EmeaStorageAccumulation {
  accumulationNo: string;
  storageRef: string;
  priority: number;
  taxAmount: number;
  reserveAmount: number;
  currencyCode: string;
  createdTs?: string;
  surveyorRef: string;
  portOfDischarge: string;
  perilCode: string;
  expiryDate: string;
  voyageRef: string;
  createdBy: string;
}

export const EMEA_STORAGE_ACCUMULATION_FIELDS = ['accumulationNo', 'storageRef', 'priority', 'taxAmount', 'reserveAmount', 'currencyCode', 'createdTs', 'surveyorRef', 'portOfDischarge', 'perilCode', 'expiryDate', 'voyageRef', 'createdBy'] as const;

/** Emea storage accumulation screens so finance can reconcile. */
export function isEmeaStorageAccumulationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage accumulation archives so finance can reconcile. */
export function isEmeaStorageAccumulationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage accumulation archives so finance can reconcile. */
export function isEmeaStorageAccumulationWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage accumulation enriches ahead of the audit cut-off. */
export function isEmeaStorageAccumulationWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

