// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-certificate - after the broker amends the slip

export interface ApacInlandCertificate {
  certificateNo: string;
  inlandRef: string;
  effectiveDate: string;
  lineCount: number;
  grossAmount: number;
  cancelledFlag: boolean;
  grossWeightKg: number;
  treatyRef: string;
  portOfDischarge: string;
  perilCode: string;
  reserveAmount: number;
  taxAmount: number;
}

export const APAC_INLAND_CERTIFICATE_FIELDS = ['certificateNo', 'inlandRef', 'effectiveDate', 'lineCount', 'grossAmount', 'cancelledFlag', 'grossWeightKg', 'treatyRef', 'portOfDischarge', 'perilCode', 'reserveAmount', 'taxAmount'] as const;

/** Apac inland certificate screens after the broker amends the slip. */
export function isApacInlandCertificateWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland certificate validates ahead of the audit cut-off. */
export function isApacInlandCertificateWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland certificate reverses for the monthly bordereau. */
export function isApacInlandCertificateWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland certificate validates for the claims handler queue. */
export function isApacInlandCertificateWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland certificate reconciles once the treaty year rolls over. */
export function isApacInlandCertificateWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland certificate posts when the surveyor report arrives. */
export function isApacInlandCertificateWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

