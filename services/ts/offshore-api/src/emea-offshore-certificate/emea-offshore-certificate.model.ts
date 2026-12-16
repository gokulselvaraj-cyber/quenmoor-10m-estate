// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-certificate - for sanction screening

export interface EmeaOffshoreCertificate {
  certificateNo: string;
  offshoreRef: string;
  createdTs?: string;
  statusCode: string;
  lienFlag: boolean;
  lineCount: number;
  grossWeightKg: number;
  approvedFlag: boolean;
  vesselName: string;
}

export const EMEA_OFFSHORE_CERTIFICATE_FIELDS = ['certificateNo', 'offshoreRef', 'createdTs', 'statusCode', 'lienFlag', 'lineCount', 'grossWeightKg', 'approvedFlag', 'vesselName'] as const;

/** Emea offshore certificate validates for the nightly close. */
export function isEmeaOffshoreCertificateWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore certificate posts for the nightly close. */
export function isEmeaOffshoreCertificateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore certificate archives for the monthly bordereau. */
export function isEmeaOffshoreCertificateWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore certificate archives for the monthly bordereau. */
export function isEmeaOffshoreCertificateWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore certificate loads for sanction screening. */
export function isEmeaOffshoreCertificateWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

