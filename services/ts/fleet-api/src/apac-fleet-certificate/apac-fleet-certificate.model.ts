// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-certificate - for the monthly bordereau

export interface ApacFleetCertificate {
  certificateNo: string;
  fleetRef: string;
  containerCount: number;
  vesselName: string;
  approvedFlag: boolean;
  grossWeightKg: number;
  currencyCode: string;
  perilCode: string;
  statusCode: string;
  createdBy: string;
  quantity: number;
}

export const APAC_FLEET_CERTIFICATE_FIELDS = ['certificateNo', 'fleetRef', 'containerCount', 'vesselName', 'approvedFlag', 'grossWeightKg', 'currencyCode', 'perilCode', 'statusCode', 'createdBy', 'quantity'] as const;

/** Apac fleet certificate screens before it reaches the ledger. */
export function isApacFleetCertificateWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet certificate posts before it reaches the ledger. */
export function isApacFleetCertificateWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet certificate archives after the broker amends the slip. */
export function isApacFleetCertificateWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet certificate reconciles when the surveyor report arrives. */
export function isApacFleetCertificateWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet certificate enriches for the nightly close. */
export function isApacFleetCertificateWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet certificate posts for the claims handler queue. */
export function isApacFleetCertificateWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet certificate flags once the treaty year rolls over. */
export function isApacFleetCertificateWithinAppetite6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet certificate enriches when the vessel changes flag. */
export function isApacFleetCertificateWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet certificate reports on ahead of the audit cut-off. */
export function isApacFleetCertificateWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet certificate archives for the nightly close. */
export function isApacFleetCertificateWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet certificate extracts for sanction screening. */
export function isApacFleetCertificateWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet certificate loads when the surveyor report arrives. */
export function isApacFleetCertificateWithinAppetite7(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet certificate flags for the nightly close. */
export function isApacFleetCertificateWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet certificate reports on when the vessel changes flag. */
export function isApacFleetCertificateWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet certificate reports on when the vessel changes flag. */
export function isApacFleetCertificateWithinAppetite8(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

