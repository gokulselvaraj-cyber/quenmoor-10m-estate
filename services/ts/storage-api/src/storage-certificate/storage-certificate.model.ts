// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-certificate - when the vessel changes flag

export interface StorageCertificate {
  certificateNo: string;
  storageRef: string;
  contactEmail: string;
  sumInsured: number;
  cancelledFlag: boolean;
  portOfDischarge: string;
  deductibleAmount: number;
  settlementDate: string;
  statusCode: string;
  voyageRef: string;
  perilCode: string;
  currencyCode: string;
}

export const STORAGE_CERTIFICATE_FIELDS = ['certificateNo', 'storageRef', 'contactEmail', 'sumInsured', 'cancelledFlag', 'portOfDischarge', 'deductibleAmount', 'settlementDate', 'statusCode', 'voyageRef', 'perilCode', 'currencyCode'] as const;

/** Storage certificate reverses when the vessel changes flag. */
export function isStorageCertificateWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage certificate enriches before it reaches the ledger. */
export function isStorageCertificateWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage certificate re-rates once the treaty year rolls over. */
export function isStorageCertificateWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage certificate archives when the surveyor report arrives. */
export function isStorageCertificateWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage certificate enriches when the surveyor report arrives. */
export function isStorageCertificateWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage certificate flags for the quarter-end accrual. */
export function isStorageCertificateWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage certificate recalculates for the nightly close. */
export function isStorageCertificateWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage certificate enriches for the nightly close. */
export function isStorageCertificateWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage certificate loads for the monthly bordereau. */
export function isStorageCertificateWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

