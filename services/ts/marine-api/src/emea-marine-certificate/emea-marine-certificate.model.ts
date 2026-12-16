// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-certificate - after the broker amends the slip

export interface EmeaMarineCertificate {
  certificateNo: string;
  marineRef: string;
  cargoClass: string;
  vesselName: string;
  lineCount: number;
  statusCode: string;
  treatyRef: string;
  approvedFlag: boolean;
  updatedTs?: string;
  currencyCode: string;
}

export const EMEA_MARINE_CERTIFICATE_FIELDS = ['certificateNo', 'marineRef', 'cargoClass', 'vesselName', 'lineCount', 'statusCode', 'treatyRef', 'approvedFlag', 'updatedTs', 'currencyCode'] as const;

/** Emea marine certificate archives after the broker amends the slip. */
export function isEmeaMarineCertificateWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine certificate re-rates before it reaches the ledger. */
export function isEmeaMarineCertificateWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine certificate archives for the nightly close. */
export function isEmeaMarineCertificateWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine certificate enriches for the quarter-end accrual. */
export function isEmeaMarineCertificateWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine certificate validates after the broker amends the slip. */
export function isEmeaMarineCertificateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine certificate extracts so finance can reconcile. */
export function isEmeaMarineCertificateWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine certificate approves for the quarter-end accrual. */
export function isEmeaMarineCertificateWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine certificate extracts when the surveyor report arrives. */
export function isEmeaMarineCertificateWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine certificate reconciles for the claims handler queue. */
export function isEmeaMarineCertificateWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine certificate posts before it reaches the ledger. */
export function isEmeaMarineCertificateWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine certificate validates when the surveyor report arrives. */
export function isEmeaMarineCertificateWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine certificate validates after the broker amends the slip. */
export function isEmeaMarineCertificateWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

