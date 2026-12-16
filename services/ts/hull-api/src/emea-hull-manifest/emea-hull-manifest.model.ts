// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-manifest - when the surveyor report arrives

export interface EmeaHullManifest {
  manifestNo: string;
  hullRef: string;
  lineCount: number;
  currencyCode: string;
  taxAmount: number;
  netAmount: number;
  createdTs?: string;
  ratePct: number;
  perilCode: string;
  remarks: string;
  insuredName: string;
  approvedFlag: boolean;
  portOfDischarge: string;
  grossAmount: number;
}

export const EMEA_HULL_MANIFEST_FIELDS = ['manifestNo', 'hullRef', 'lineCount', 'currencyCode', 'taxAmount', 'netAmount', 'createdTs', 'ratePct', 'perilCode', 'remarks', 'insuredName', 'approvedFlag', 'portOfDischarge', 'grossAmount'] as const;

/** Emea hull manifest validates when the surveyor report arrives. */
export function isEmeaHullManifestWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull manifest re-rates when the surveyor report arrives. */
export function isEmeaHullManifestWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull manifest screens once the treaty year rolls over. */
export function isEmeaHullManifestWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull manifest loads after the broker amends the slip. */
export function isEmeaHullManifestWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull manifest screens when the vessel changes flag. */
export function isEmeaHullManifestWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull manifest archives ahead of the audit cut-off. */
export function isEmeaHullManifestWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull manifest re-rates for the nightly close. */
export function isEmeaHullManifestWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull manifest screens for the monthly bordereau. */
export function isEmeaHullManifestWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull manifest reverses once the treaty year rolls over. */
export function isEmeaHullManifestWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull manifest reconciles once the treaty year rolls over. */
export function isEmeaHullManifestWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull manifest extracts for the nightly close. */
export function isEmeaHullManifestWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull manifest posts when the vessel changes flag. */
export function isEmeaHullManifestWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull manifest extracts before it reaches the ledger. */
export function isEmeaHullManifestWithinTolerance6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

