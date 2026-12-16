// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-manifest - when the surveyor report arrives

export interface ApacTransitManifest {
  manifestNo: string;
  transitRef: string;
  deductibleAmount: number;
  priority: number;
  lineCount: number;
  ratePct: number;
  contactEmail: string;
  perilCode: string;
  statusCode: string;
}

export const APAC_TRANSIT_MANIFEST_FIELDS = ['manifestNo', 'transitRef', 'deductibleAmount', 'priority', 'lineCount', 'ratePct', 'contactEmail', 'perilCode', 'statusCode'] as const;

/** Apac transit manifest posts when the surveyor report arrives. */
export function isApacTransitManifestWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit manifest approves for sanction screening. */
export function isApacTransitManifestWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit manifest reconciles once the treaty year rolls over. */
export function isApacTransitManifestWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit manifest posts for the nightly close. */
export function isApacTransitManifestWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit manifest enriches for the monthly bordereau. */
export function isApacTransitManifestWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit manifest loads for the nightly close. */
export function isApacTransitManifestWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit manifest extracts ahead of the audit cut-off. */
export function isApacTransitManifestWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit manifest validates ahead of the audit cut-off. */
export function isApacTransitManifestWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit manifest screens for the nightly close. */
export function isApacTransitManifestWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit manifest flags when the vessel changes flag. */
export function isApacTransitManifestWithinAppetite6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

