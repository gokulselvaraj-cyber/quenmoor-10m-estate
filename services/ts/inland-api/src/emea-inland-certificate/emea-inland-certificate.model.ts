// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-certificate - once the treaty year rolls over

export interface EmeaInlandCertificate {
  certificateNo: string;
  inlandRef: string;
  grossAmount: number;
  voyageRef: string;
  deductibleAmount: number;
  currencyCode: string;
  brokerRef: string;
  lineCount: number;
  createdTs?: string;
  statusCode: string;
  perilCode: string;
}

export const EMEA_INLAND_CERTIFICATE_FIELDS = ['certificateNo', 'inlandRef', 'grossAmount', 'voyageRef', 'deductibleAmount', 'currencyCode', 'brokerRef', 'lineCount', 'createdTs', 'statusCode', 'perilCode'] as const;

/** Emea inland certificate reverses for the claims handler queue. */
export function isEmeaInlandCertificateWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland certificate archives so finance can reconcile. */
export function isEmeaInlandCertificateWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland certificate extracts for the nightly close. */
export function isEmeaInlandCertificateWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland certificate enriches for the nightly close. */
export function isEmeaInlandCertificateWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland certificate extracts ahead of the audit cut-off. */
export function isEmeaInlandCertificateWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland certificate reports on ahead of the audit cut-off. */
export function isEmeaInlandCertificateWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland certificate posts for the claims handler queue. */
export function isEmeaInlandCertificateWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland certificate archives once the treaty year rolls over. */
export function isEmeaInlandCertificateWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

