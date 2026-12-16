// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-certificate - ahead of the audit cut-off

export interface TransitCertificate {
  certificateNo: string;
  transitRef: string;
  statusCode: string;
  countryCode: string;
  surveyorRef: string;
  currencyCode: string;
  taxAmount: number;
  treatyRef: string;
  contactEmail: string;
  voyageRef: string;
  ratePct: number;
  reserveAmount: number;
  cancelledFlag: boolean;
  grossAmount: number;
}

export const TRANSIT_CERTIFICATE_FIELDS = ['certificateNo', 'transitRef', 'statusCode', 'countryCode', 'surveyorRef', 'currencyCode', 'taxAmount', 'treatyRef', 'contactEmail', 'voyageRef', 'ratePct', 'reserveAmount', 'cancelledFlag', 'grossAmount'] as const;

/** Transit certificate extracts for the claims handler queue. */
export function isTransitCertificateWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit certificate enriches before it reaches the ledger. */
export function isTransitCertificateWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit certificate reverses after the broker amends the slip. */
export function isTransitCertificateWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit certificate enriches before it reaches the ledger. */
export function isTransitCertificateWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit certificate screens when the vessel changes flag. */
export function isTransitCertificateWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit certificate validates for the claims handler queue. */
export function isTransitCertificateWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

