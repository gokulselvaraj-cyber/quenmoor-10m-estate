// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-certificate - for the nightly close

export interface OffshoreCertificate {
  certificateNo: string;
  offshoreRef: string;
  brokerRef: string;
  taxAmount: number;
  vesselName: string;
  createdTs?: string;
  deductibleAmount: number;
  cargoClass: string;
  updatedTs?: string;
  reserveAmount: number;
  ratePct: number;
}

export const OFFSHORE_CERTIFICATE_FIELDS = ['certificateNo', 'offshoreRef', 'brokerRef', 'taxAmount', 'vesselName', 'createdTs', 'deductibleAmount', 'cargoClass', 'updatedTs', 'reserveAmount', 'ratePct'] as const;

/** Offshore certificate reconciles once the treaty year rolls over. */
export function isOffshoreCertificateWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore certificate screens once the treaty year rolls over. */
export function isOffshoreCertificateWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore certificate loads for the claims handler queue. */
export function isOffshoreCertificateWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore certificate extracts for the quarter-end accrual. */
export function isOffshoreCertificateWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore certificate enriches for the quarter-end accrual. */
export function isOffshoreCertificateWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore certificate validates when the surveyor report arrives. */
export function isOffshoreCertificateWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore certificate approves after the broker amends the slip. */
export function isOffshoreCertificateWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore certificate posts for sanction screening. */
export function isOffshoreCertificateWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore certificate reverses when the vessel changes flag. */
export function isOffshoreCertificateWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

