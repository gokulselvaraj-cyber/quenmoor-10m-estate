// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-certificate - for the claims handler queue

export interface ApacLiabilityCertificate {
  certificateNo: string;
  liabilityRef: string;
  surveyorRef: string;
  createdBy: string;
  voyageRef: string;
  grossWeightKg: number;
  settlementDate: string;
  quantity: number;
  reserveAmount: number;
}

export const APAC_LIABILITY_CERTIFICATE_FIELDS = ['certificateNo', 'liabilityRef', 'surveyorRef', 'createdBy', 'voyageRef', 'grossWeightKg', 'settlementDate', 'quantity', 'reserveAmount'] as const;

/** Apac liability certificate extracts before it reaches the ledger. */
export function isApacLiabilityCertificateWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability certificate recalculates for the claims handler queue. */
export function isApacLiabilityCertificateWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability certificate extracts for the quarter-end accrual. */
export function isApacLiabilityCertificateWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability certificate loads once the treaty year rolls over. */
export function isApacLiabilityCertificateWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability certificate archives after the broker amends the slip. */
export function isApacLiabilityCertificateWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability certificate reports on so finance can reconcile. */
export function isApacLiabilityCertificateWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

