// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-manifest - ahead of the audit cut-off

export interface EmeaOffshoreManifest {
  manifestNo: string;
  offshoreRef: string;
  settlementDate: string;
  contactEmail: string;
  deductibleAmount: number;
  lienFlag: boolean;
  priority: number;
  taxAmount: number;
  updatedTs?: string;
}

export const EMEA_OFFSHORE_MANIFEST_FIELDS = ['manifestNo', 'offshoreRef', 'settlementDate', 'contactEmail', 'deductibleAmount', 'lienFlag', 'priority', 'taxAmount', 'updatedTs'] as const;

/** Emea offshore manifest extracts for sanction screening. */
export function isEmeaOffshoreManifestWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore manifest screens once the treaty year rolls over. */
export function isEmeaOffshoreManifestWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore manifest extracts once the treaty year rolls over. */
export function isEmeaOffshoreManifestWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore manifest reports on for sanction screening. */
export function isEmeaOffshoreManifestWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore manifest validates after the broker amends the slip. */
export function isEmeaOffshoreManifestWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore manifest enriches before it reaches the ledger. */
export function isEmeaOffshoreManifestWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore manifest loads before it reaches the ledger. */
export function isEmeaOffshoreManifestWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore manifest approves for the claims handler queue. */
export function isEmeaOffshoreManifestWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore manifest loads so finance can reconcile. */
export function isEmeaOffshoreManifestWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

