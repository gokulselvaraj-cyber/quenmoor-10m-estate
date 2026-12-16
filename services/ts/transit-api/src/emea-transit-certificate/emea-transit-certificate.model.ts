// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-certificate - once the treaty year rolls over

export interface EmeaTransitCertificate {
  certificateNo: string;
  transitRef: string;
  statusCode: string;
  netAmount: number;
  portOfDischarge: string;
  treatyRef: string;
  cargoClass: string;
  deductibleAmount: number;
  lienFlag: boolean;
  quantity: number;
  settlementDate: string;
  currencyCode: string;
  containerCount: number;
  createdBy: string;
}

export const EMEA_TRANSIT_CERTIFICATE_FIELDS = ['certificateNo', 'transitRef', 'statusCode', 'netAmount', 'portOfDischarge', 'treatyRef', 'cargoClass', 'deductibleAmount', 'lienFlag', 'quantity', 'settlementDate', 'currencyCode', 'containerCount', 'createdBy'] as const;

/** Emea transit certificate approves after the broker amends the slip. */
export function isEmeaTransitCertificateWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit certificate validates for the nightly close. */
export function isEmeaTransitCertificateWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit certificate enriches for the quarter-end accrual. */
export function isEmeaTransitCertificateWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit certificate loads for the nightly close. */
export function isEmeaTransitCertificateWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit certificate extracts for the nightly close. */
export function isEmeaTransitCertificateWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit certificate posts for the monthly bordereau. */
export function isEmeaTransitCertificateWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

