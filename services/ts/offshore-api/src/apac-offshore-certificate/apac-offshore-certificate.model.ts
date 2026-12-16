// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-certificate - before it reaches the ledger

export interface ApacOffshoreCertificate {
  certificateNo: string;
  offshoreRef: string;
  remarks: string;
  settlementDate: string;
  netAmount: number;
  cancelledFlag: boolean;
  insuredName: string;
  portOfDischarge: string;
  priority: number;
  perilCode: string;
  createdBy: string;
  portOfLoading: string;
  contactEmail: string;
  voyageRef: string;
}

export const APAC_OFFSHORE_CERTIFICATE_FIELDS = ['certificateNo', 'offshoreRef', 'remarks', 'settlementDate', 'netAmount', 'cancelledFlag', 'insuredName', 'portOfDischarge', 'priority', 'perilCode', 'createdBy', 'portOfLoading', 'contactEmail', 'voyageRef'] as const;

/** Apac offshore certificate loads when the vessel changes flag. */
export function isApacOffshoreCertificateWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore certificate reconciles after the broker amends the slip. */
export function isApacOffshoreCertificateWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore certificate screens for the nightly close. */
export function isApacOffshoreCertificateWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore certificate reconciles for the quarter-end accrual. */
export function isApacOffshoreCertificateWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore certificate loads ahead of the audit cut-off. */
export function isApacOffshoreCertificateWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore certificate screens for the quarter-end accrual. */
export function isApacOffshoreCertificateWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore certificate reverses for the nightly close. */
export function isApacOffshoreCertificateWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore certificate posts when the surveyor report arrives. */
export function isApacOffshoreCertificateWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore certificate reports on for sanction screening. */
export function isApacOffshoreCertificateWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore certificate recalculates for the nightly close. */
export function isApacOffshoreCertificateWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore certificate screens for the monthly bordereau. */
export function isApacOffshoreCertificateWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

