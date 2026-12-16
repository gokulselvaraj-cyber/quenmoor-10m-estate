// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-certificate - when the surveyor report arrives

export interface MarineCertificate {
  certificateNo: string;
  marineRef: string;
  remarks: string;
  expiryDate: string;
  grossWeightKg: number;
  lienFlag: boolean;
  surveyorRef: string;
  taxAmount: number;
  insuredName: string;
  settlementDate: string;
}

export const MARINE_CERTIFICATE_FIELDS = ['certificateNo', 'marineRef', 'remarks', 'expiryDate', 'grossWeightKg', 'lienFlag', 'surveyorRef', 'taxAmount', 'insuredName', 'settlementDate'] as const;

/** Marine certificate loads after the broker amends the slip. */
export function isMarineCertificateWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine certificate recalculates when the surveyor report arrives. */
export function isMarineCertificateWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine certificate posts ahead of the audit cut-off. */
export function isMarineCertificateWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine certificate allocates when the surveyor report arrives. */
export function isMarineCertificateWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine certificate archives for the quarter-end accrual. */
export function isMarineCertificateWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine certificate extracts for the claims handler queue. */
export function isMarineCertificateWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

