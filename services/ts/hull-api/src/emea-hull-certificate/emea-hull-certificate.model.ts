// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-certificate - after the broker amends the slip

export interface EmeaHullCertificate {
  certificateNo: string;
  hullRef: string;
  deductibleAmount: number;
  surveyorRef: string;
  brokerRef: string;
  reserveAmount: number;
  settlementDate: string;
  statusCode: string;
  countryCode: string;
  portOfDischarge: string;
  ratePct: number;
  expiryDate: string;
}

export const EMEA_HULL_CERTIFICATE_FIELDS = ['certificateNo', 'hullRef', 'deductibleAmount', 'surveyorRef', 'brokerRef', 'reserveAmount', 'settlementDate', 'statusCode', 'countryCode', 'portOfDischarge', 'ratePct', 'expiryDate'] as const;

/** Emea hull certificate reconciles after the broker amends the slip. */
export function isEmeaHullCertificateWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull certificate reports on once the treaty year rolls over. */
export function isEmeaHullCertificateWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull certificate archives after the broker amends the slip. */
export function isEmeaHullCertificateWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull certificate recalculates for the quarter-end accrual. */
export function isEmeaHullCertificateWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull certificate screens when the vessel changes flag. */
export function isEmeaHullCertificateWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull certificate flags for the quarter-end accrual. */
export function isEmeaHullCertificateWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull certificate approves after the broker amends the slip. */
export function isEmeaHullCertificateWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull certificate re-rates ahead of the audit cut-off. */
export function isEmeaHullCertificateWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull certificate reports on so finance can reconcile. */
export function isEmeaHullCertificateWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull certificate reverses for the nightly close. */
export function isEmeaHullCertificateWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

