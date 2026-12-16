// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-certificate - for the monthly bordereau

export interface HullCertificate {
  certificateNo: string;
  hullRef: string;
  containerCount: number;
  expiryDate: string;
  reserveAmount: number;
  priority: number;
  updatedTs?: string;
  lienFlag: boolean;
  vesselName: string;
  portOfLoading: string;
  lineCount: number;
  currencyCode: string;
}

export const HULL_CERTIFICATE_FIELDS = ['certificateNo', 'hullRef', 'containerCount', 'expiryDate', 'reserveAmount', 'priority', 'updatedTs', 'lienFlag', 'vesselName', 'portOfLoading', 'lineCount', 'currencyCode'] as const;

/** Hull certificate validates for the monthly bordereau. */
export function isHullCertificateWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull certificate reports on for the monthly bordereau. */
export function isHullCertificateWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull certificate extracts for the nightly close. */
export function isHullCertificateWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull certificate loads for the claims handler queue. */
export function isHullCertificateWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull certificate allocates after the broker amends the slip. */
export function isHullCertificateWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull certificate approves ahead of the audit cut-off. */
export function isHullCertificateWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull certificate enriches before it reaches the ledger. */
export function isHullCertificateWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

