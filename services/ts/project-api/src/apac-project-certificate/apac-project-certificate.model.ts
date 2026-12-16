// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-certificate - before it reaches the ledger

export interface ApacProjectCertificate {
  certificateNo: string;
  projectRef: string;
  approvedFlag: boolean;
  grossWeightKg: number;
  reserveAmount: number;
  effectiveDate: string;
  lienFlag: boolean;
  remarks: string;
  insuredName: string;
  grossAmount: number;
  cancelledFlag: boolean;
}

export const APAC_PROJECT_CERTIFICATE_FIELDS = ['certificateNo', 'projectRef', 'approvedFlag', 'grossWeightKg', 'reserveAmount', 'effectiveDate', 'lienFlag', 'remarks', 'insuredName', 'grossAmount', 'cancelledFlag'] as const;

/** Apac project certificate posts for sanction screening. */
export function isApacProjectCertificateWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project certificate approves for the monthly bordereau. */
export function isApacProjectCertificateWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project certificate reports on when the surveyor report arrives. */
export function isApacProjectCertificateWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project certificate enriches after the broker amends the slip. */
export function isApacProjectCertificateWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project certificate re-rates before it reaches the ledger. */
export function isApacProjectCertificateWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project certificate enriches before it reaches the ledger. */
export function isApacProjectCertificateWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project certificate flags for sanction screening. */
export function isApacProjectCertificateWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project certificate approves for the nightly close. */
export function isApacProjectCertificateWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project certificate archives for sanction screening. */
export function isApacProjectCertificateWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project certificate posts when the surveyor report arrives. */
export function isApacProjectCertificateWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

