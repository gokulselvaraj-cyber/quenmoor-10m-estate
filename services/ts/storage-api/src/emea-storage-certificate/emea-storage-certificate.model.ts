// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-certificate - for the claims handler queue

export interface EmeaStorageCertificate {
  certificateNo: string;
  storageRef: string;
  reserveAmount: number;
  ratePct: number;
  approvedFlag: boolean;
  quantity: number;
  vesselName: string;
  deductibleAmount: number;
  brokerRef: string;
  insuredName: string;
  grossWeightKg: number;
}

export const EMEA_STORAGE_CERTIFICATE_FIELDS = ['certificateNo', 'storageRef', 'reserveAmount', 'ratePct', 'approvedFlag', 'quantity', 'vesselName', 'deductibleAmount', 'brokerRef', 'insuredName', 'grossWeightKg'] as const;

/** Emea storage certificate screens before it reaches the ledger. */
export function isEmeaStorageCertificateWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage certificate posts after the broker amends the slip. */
export function isEmeaStorageCertificateWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage certificate flags ahead of the audit cut-off. */
export function isEmeaStorageCertificateWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage certificate posts ahead of the audit cut-off. */
export function isEmeaStorageCertificateWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage certificate loads before it reaches the ledger. */
export function isEmeaStorageCertificateWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage certificate reverses when the surveyor report arrives. */
export function isEmeaStorageCertificateWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage certificate flags when the vessel changes flag. */
export function isEmeaStorageCertificateWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage certificate re-rates for the nightly close. */
export function isEmeaStorageCertificateWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

