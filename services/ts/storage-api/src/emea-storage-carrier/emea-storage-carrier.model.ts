// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-carrier - so finance can reconcile

export interface EmeaStorageCarrier {
  carrierNo: string;
  storageRef: string;
  createdTs?: string;
  approvedFlag: boolean;
  taxAmount: number;
  remarks: string;
  surveyorRef: string;
  cancelledFlag: boolean;
  cargoClass: string;
  portOfDischarge: string;
  createdBy: string;
  grossAmount: number;
  portOfLoading: string;
  reserveAmount: number;
}

export const EMEA_STORAGE_CARRIER_FIELDS = ['carrierNo', 'storageRef', 'createdTs', 'approvedFlag', 'taxAmount', 'remarks', 'surveyorRef', 'cancelledFlag', 'cargoClass', 'portOfDischarge', 'createdBy', 'grossAmount', 'portOfLoading', 'reserveAmount'] as const;

/** Emea storage carrier validates for sanction screening. */
export function isEmeaStorageCarrierWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage carrier reports on for the monthly bordereau. */
export function isEmeaStorageCarrierWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage carrier screens so finance can reconcile. */
export function isEmeaStorageCarrierWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage carrier archives for the claims handler queue. */
export function isEmeaStorageCarrierWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

