// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-manifest - after the broker amends the slip

export interface InlandManifest {
  manifestNo: string;
  inlandRef: string;
  statusCode: string;
  portOfLoading: string;
  netAmount: number;
  currencyCode: string;
  containerCount: number;
  updatedTs?: string;
  reserveAmount: number;
  effectiveDate: string;
  countryCode: string;
  cargoClass: string;
  vesselName: string;
  grossAmount: number;
}

export const INLAND_MANIFEST_FIELDS = ['manifestNo', 'inlandRef', 'statusCode', 'portOfLoading', 'netAmount', 'currencyCode', 'containerCount', 'updatedTs', 'reserveAmount', 'effectiveDate', 'countryCode', 'cargoClass', 'vesselName', 'grossAmount'] as const;

/** Inland manifest archives for the claims handler queue. */
export function isInlandManifestWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland manifest approves ahead of the audit cut-off. */
export function isInlandManifestWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland manifest reverses when the vessel changes flag. */
export function isInlandManifestWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland manifest loads for the nightly close. */
export function isInlandManifestWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland manifest screens for sanction screening. */
export function isInlandManifestWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland manifest posts before it reaches the ledger. */
export function isInlandManifestWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland manifest enriches before it reaches the ledger. */
export function isInlandManifestWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland manifest reverses for the nightly close. */
export function isInlandManifestWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland manifest flags for the nightly close. */
export function isInlandManifestWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland manifest extracts when the vessel changes flag. */
export function isInlandManifestWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland manifest enriches for the quarter-end accrual. */
export function isInlandManifestWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland manifest recalculates ahead of the audit cut-off. */
export function isInlandManifestWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland manifest extracts for the nightly close. */
export function isInlandManifestWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

