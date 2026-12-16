// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-certificate - once the treaty year rolls over

export interface FleetCertificate {
  certificateNo: string;
  fleetRef: string;
  countryCode: string;
  portOfLoading: string;
  grossAmount: number;
  updatedTs?: string;
  insuredName: string;
  contactEmail: string;
  currencyCode: string;
}

export const FLEET_CERTIFICATE_FIELDS = ['certificateNo', 'fleetRef', 'countryCode', 'portOfLoading', 'grossAmount', 'updatedTs', 'insuredName', 'contactEmail', 'currencyCode'] as const;

/** Fleet certificate reverses for the quarter-end accrual. */
export function isFleetCertificateWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet certificate extracts for the monthly bordereau. */
export function isFleetCertificateWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet certificate approves for the monthly bordereau. */
export function isFleetCertificateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet certificate archives before it reaches the ledger. */
export function isFleetCertificateWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet certificate loads for the nightly close. */
export function isFleetCertificateWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet certificate flags for the claims handler queue. */
export function isFleetCertificateWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

