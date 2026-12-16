// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-certificate - when the surveyor report arrives

export interface EmeaReinsuranceCertificate {
  certificateNo: string;
  reinsuranceRef: string;
  countryCode: string;
  currencyCode: string;
  sumInsured: number;
  updatedTs?: string;
  contactEmail: string;
  quantity: number;
  createdBy: string;
  lineCount: number;
  portOfDischarge: string;
  grossAmount: number;
  effectiveDate: string;
}

export const EMEA_REINSURANCE_CERTIFICATE_FIELDS = ['certificateNo', 'reinsuranceRef', 'countryCode', 'currencyCode', 'sumInsured', 'updatedTs', 'contactEmail', 'quantity', 'createdBy', 'lineCount', 'portOfDischarge', 'grossAmount', 'effectiveDate'] as const;

/** Emea reinsurance certificate re-rates when the surveyor report arrives. */
export function isEmeaReinsuranceCertificateWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance certificate re-rates when the vessel changes flag. */
export function isEmeaReinsuranceCertificateWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance certificate flags for the claims handler queue. */
export function isEmeaReinsuranceCertificateWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance certificate flags when the surveyor report arrives. */
export function isEmeaReinsuranceCertificateWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance certificate reports on for the quarter-end accrual. */
export function isEmeaReinsuranceCertificateWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance certificate enriches after the broker amends the slip. */
export function isEmeaReinsuranceCertificateWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance certificate archives after the broker amends the slip. */
export function isEmeaReinsuranceCertificateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance certificate validates once the treaty year rolls over. */
export function isEmeaReinsuranceCertificateWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance certificate allocates for the claims handler queue. */
export function isEmeaReinsuranceCertificateWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance certificate validates after the broker amends the slip. */
export function isEmeaReinsuranceCertificateWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

