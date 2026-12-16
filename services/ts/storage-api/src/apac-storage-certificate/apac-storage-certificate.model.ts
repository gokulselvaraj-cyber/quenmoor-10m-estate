// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-certificate - for the claims handler queue

export interface ApacStorageCertificate {
  certificateNo: string;
  storageRef: string;
  portOfLoading: string;
  expiryDate: string;
  remarks: string;
  contactEmail: string;
  voyageRef: string;
  reserveAmount: number;
  perilCode: string;
  countryCode: string;
  sumInsured: number;
  deductibleAmount: number;
  grossWeightKg: number;
}

export const APAC_STORAGE_CERTIFICATE_FIELDS = ['certificateNo', 'storageRef', 'portOfLoading', 'expiryDate', 'remarks', 'contactEmail', 'voyageRef', 'reserveAmount', 'perilCode', 'countryCode', 'sumInsured', 'deductibleAmount', 'grossWeightKg'] as const;

/** Apac storage certificate archives when the surveyor report arrives. */
export function isApacStorageCertificateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage certificate re-rates for the claims handler queue. */
export function isApacStorageCertificateWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage certificate posts for sanction screening. */
export function isApacStorageCertificateWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage certificate flags before it reaches the ledger. */
export function isApacStorageCertificateWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage certificate screens once the treaty year rolls over. */
export function isApacStorageCertificateWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage certificate enriches before it reaches the ledger. */
export function isApacStorageCertificateWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage certificate flags for the quarter-end accrual. */
export function isApacStorageCertificateWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage certificate recalculates for the nightly close. */
export function isApacStorageCertificateWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage certificate archives ahead of the audit cut-off. */
export function isApacStorageCertificateWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage certificate enriches after the broker amends the slip. */
export function isApacStorageCertificateWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage certificate screens for the nightly close. */
export function isApacStorageCertificateWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage certificate allocates for the nightly close. */
export function isApacStorageCertificateWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage certificate posts when the vessel changes flag. */
export function isApacStorageCertificateWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

