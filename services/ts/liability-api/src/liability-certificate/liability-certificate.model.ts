// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-certificate - for the quarter-end accrual

export interface LiabilityCertificate {
  certificateNo: string;
  liabilityRef: string;
  statusCode: string;
  deductibleAmount: number;
  treatyRef: string;
  brokerRef: string;
  priority: number;
  vesselName: string;
  effectiveDate: string;
  createdBy: string;
  containerCount: number;
}

export const LIABILITY_CERTIFICATE_FIELDS = ['certificateNo', 'liabilityRef', 'statusCode', 'deductibleAmount', 'treatyRef', 'brokerRef', 'priority', 'vesselName', 'effectiveDate', 'createdBy', 'containerCount'] as const;

/** Liability certificate reverses for the quarter-end accrual. */
export function isLiabilityCertificateWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability certificate reverses ahead of the audit cut-off. */
export function isLiabilityCertificateWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability certificate flags when the vessel changes flag. */
export function isLiabilityCertificateWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability certificate approves for the quarter-end accrual. */
export function isLiabilityCertificateWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability certificate reverses for sanction screening. */
export function isLiabilityCertificateWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

