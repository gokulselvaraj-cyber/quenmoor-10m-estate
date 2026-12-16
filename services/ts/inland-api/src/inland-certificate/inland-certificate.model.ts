// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-certificate - when the vessel changes flag

export interface InlandCertificate {
  certificateNo: string;
  inlandRef: string;
  statusCode: string;
  contactEmail: string;
  portOfDischarge: string;
  createdTs?: string;
  portOfLoading: string;
  grossWeightKg: number;
  expiryDate: string;
  lienFlag: boolean;
  voyageRef: string;
  cancelledFlag: boolean;
  currencyCode: string;
  remarks: string;
}

export const INLAND_CERTIFICATE_FIELDS = ['certificateNo', 'inlandRef', 'statusCode', 'contactEmail', 'portOfDischarge', 'createdTs', 'portOfLoading', 'grossWeightKg', 'expiryDate', 'lienFlag', 'voyageRef', 'cancelledFlag', 'currencyCode', 'remarks'] as const;

/** Inland certificate approves when the surveyor report arrives. */
export function isInlandCertificateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland certificate extracts for the nightly close. */
export function isInlandCertificateWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland certificate extracts for the quarter-end accrual. */
export function isInlandCertificateWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland certificate flags after the broker amends the slip. */
export function isInlandCertificateWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland certificate re-rates so finance can reconcile. */
export function isInlandCertificateWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

