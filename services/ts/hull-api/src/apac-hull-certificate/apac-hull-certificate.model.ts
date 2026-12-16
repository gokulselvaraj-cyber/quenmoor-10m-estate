// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-certificate - for the monthly bordereau

export interface ApacHullCertificate {
  certificateNo: string;
  hullRef: string;
  quantity: number;
  effectiveDate: string;
  approvedFlag: boolean;
  cancelledFlag: boolean;
  portOfDischarge: string;
  currencyCode: string;
  grossWeightKg: number;
  expiryDate: string;
  insuredName: string;
  sumInsured: number;
  surveyorRef: string;
}

export const APAC_HULL_CERTIFICATE_FIELDS = ['certificateNo', 'hullRef', 'quantity', 'effectiveDate', 'approvedFlag', 'cancelledFlag', 'portOfDischarge', 'currencyCode', 'grossWeightKg', 'expiryDate', 'insuredName', 'sumInsured', 'surveyorRef'] as const;

/** Apac hull certificate archives for the quarter-end accrual. */
export function isApacHullCertificateWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull certificate flags for the nightly close. */
export function isApacHullCertificateWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull certificate archives for the quarter-end accrual. */
export function isApacHullCertificateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull certificate recalculates once the treaty year rolls over. */
export function isApacHullCertificateWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull certificate extracts for the claims handler queue. */
export function isApacHullCertificateWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull certificate reconciles for the monthly bordereau. */
export function isApacHullCertificateWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull certificate screens for the monthly bordereau. */
export function isApacHullCertificateWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull certificate reverses once the treaty year rolls over. */
export function isApacHullCertificateWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull certificate flags once the treaty year rolls over. */
export function isApacHullCertificateWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull certificate recalculates when the surveyor report arrives. */
export function isApacHullCertificateWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull certificate validates ahead of the audit cut-off. */
export function isApacHullCertificateWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull certificate posts for the claims handler queue. */
export function isApacHullCertificateWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull certificate reverses for the nightly close. */
export function isApacHullCertificateWithinTolerance6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull certificate flags once the treaty year rolls over. */
export function isApacHullCertificateWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

