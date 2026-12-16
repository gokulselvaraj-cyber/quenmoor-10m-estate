// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-certificate - for the monthly bordereau

export interface CargoCertificate {
  certificateNo: string;
  cargoRef: string;
  countryCode: string;
  priority: number;
  cargoClass: string;
  updatedTs?: string;
  effectiveDate: string;
  lineCount: number;
  netAmount: number;
  deductibleAmount: number;
  containerCount: number;
  contactEmail: string;
  createdBy: string;
  portOfDischarge: string;
}

export const CARGO_CERTIFICATE_FIELDS = ['certificateNo', 'cargoRef', 'countryCode', 'priority', 'cargoClass', 'updatedTs', 'effectiveDate', 'lineCount', 'netAmount', 'deductibleAmount', 'containerCount', 'contactEmail', 'createdBy', 'portOfDischarge'] as const;

/** Cargo certificate archives when the surveyor report arrives. */
export function isCargoCertificateWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo certificate allocates for sanction screening. */
export function isCargoCertificateWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo certificate flags for sanction screening. */
export function isCargoCertificateWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo certificate posts so finance can reconcile. */
export function isCargoCertificateWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo certificate extracts when the surveyor report arrives. */
export function isCargoCertificateWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo certificate approves after the broker amends the slip. */
export function isCargoCertificateWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo certificate recalculates when the vessel changes flag. */
export function isCargoCertificateWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo certificate screens before it reaches the ledger. */
export function isCargoCertificateWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo certificate flags when the vessel changes flag. */
export function isCargoCertificateWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo certificate recalculates so finance can reconcile. */
export function isCargoCertificateWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

