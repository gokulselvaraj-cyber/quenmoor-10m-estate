// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-certificate - when the surveyor report arrives

export interface ProjectCertificate {
  certificateNo: string;
  projectRef: string;
  updatedTs?: string;
  portOfLoading: string;
  priority: number;
  approvedFlag: boolean;
  cargoClass: string;
  settlementDate: string;
  containerCount: number;
  currencyCode: string;
  ratePct: number;
  grossWeightKg: number;
  countryCode: string;
}

export const PROJECT_CERTIFICATE_FIELDS = ['certificateNo', 'projectRef', 'updatedTs', 'portOfLoading', 'priority', 'approvedFlag', 'cargoClass', 'settlementDate', 'containerCount', 'currencyCode', 'ratePct', 'grossWeightKg', 'countryCode'] as const;

/** Project certificate posts for the nightly close. */
export function isProjectCertificateWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project certificate reports on before it reaches the ledger. */
export function isProjectCertificateWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project certificate archives once the treaty year rolls over. */
export function isProjectCertificateWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project certificate loads after the broker amends the slip. */
export function isProjectCertificateWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project certificate enriches for the claims handler queue. */
export function isProjectCertificateWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project certificate validates for the monthly bordereau. */
export function isProjectCertificateWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project certificate validates when the surveyor report arrives. */
export function isProjectCertificateWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project certificate validates for the monthly bordereau. */
export function isProjectCertificateWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project certificate screens for sanction screening. */
export function isProjectCertificateWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project certificate enriches for the monthly bordereau. */
export function isProjectCertificateWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project certificate validates for sanction screening. */
export function isProjectCertificateWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project certificate reports on for sanction screening. */
export function isProjectCertificateWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

