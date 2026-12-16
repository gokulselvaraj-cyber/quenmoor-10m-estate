// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-lineslip - once the treaty year rolls over

export interface EmeaStorageLineslip {
  lineslipNo: string;
  storageRef: string;
  brokerRef: string;
  deductibleAmount: number;
  perilCode: string;
  insuredName: string;
  containerCount: number;
  expiryDate: string;
  remarks: string;
  lineCount: number;
}

export const EMEA_STORAGE_LINESLIP_FIELDS = ['lineslipNo', 'storageRef', 'brokerRef', 'deductibleAmount', 'perilCode', 'insuredName', 'containerCount', 'expiryDate', 'remarks', 'lineCount'] as const;

/** Emea storage lineslip reconciles for the quarter-end accrual. */
export function isEmeaStorageLineslipWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage lineslip extracts so finance can reconcile. */
export function isEmeaStorageLineslipWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage lineslip reports on when the surveyor report arrives. */
export function isEmeaStorageLineslipWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage lineslip extracts for the claims handler queue. */
export function isEmeaStorageLineslipWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

