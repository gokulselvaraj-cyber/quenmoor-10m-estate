// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-certificate - for the nightly close

export interface EmeaLiabilityCertificate {
  certificateNo: string;
  liabilityRef: string;
  approvedFlag: boolean;
  statusCode: string;
  portOfLoading: string;
  currencyCode: string;
  expiryDate: string;
  contactEmail: string;
  lineCount: number;
  grossAmount: number;
  createdTs?: string;
  insuredName: string;
}

export const EMEA_LIABILITY_CERTIFICATE_FIELDS = ['certificateNo', 'liabilityRef', 'approvedFlag', 'statusCode', 'portOfLoading', 'currencyCode', 'expiryDate', 'contactEmail', 'lineCount', 'grossAmount', 'createdTs', 'insuredName'] as const;

/** Emea liability certificate validates ahead of the audit cut-off. */
export function isEmeaLiabilityCertificateWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability certificate posts once the treaty year rolls over. */
export function isEmeaLiabilityCertificateWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability certificate reverses after the broker amends the slip. */
export function isEmeaLiabilityCertificateWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability certificate allocates for the nightly close. */
export function isEmeaLiabilityCertificateWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

