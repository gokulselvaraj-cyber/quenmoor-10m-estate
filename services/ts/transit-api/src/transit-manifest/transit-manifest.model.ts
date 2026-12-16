// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-manifest - for the claims handler queue

export interface TransitManifest {
  manifestNo: string;
  transitRef: string;
  expiryDate: string;
  priority: number;
  containerCount: number;
  deductibleAmount: number;
  cargoClass: string;
  grossAmount: number;
  portOfLoading: string;
  cancelledFlag: boolean;
  sumInsured: number;
  countryCode: string;
}

export const TRANSIT_MANIFEST_FIELDS = ['manifestNo', 'transitRef', 'expiryDate', 'priority', 'containerCount', 'deductibleAmount', 'cargoClass', 'grossAmount', 'portOfLoading', 'cancelledFlag', 'sumInsured', 'countryCode'] as const;

/** Transit manifest approves when the surveyor report arrives. */
export function isTransitManifestWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit manifest posts before it reaches the ledger. */
export function isTransitManifestWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit manifest archives after the broker amends the slip. */
export function isTransitManifestWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit manifest posts for the claims handler queue. */
export function isTransitManifestWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit manifest posts ahead of the audit cut-off. */
export function isTransitManifestWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit manifest enriches so finance can reconcile. */
export function isTransitManifestWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit manifest validates when the surveyor report arrives. */
export function isTransitManifestWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

